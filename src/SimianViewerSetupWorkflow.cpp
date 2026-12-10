#include "SimianViewerSetupWorkflow.h"

#include "SimianViewerSetupPlugin.h"

#include <AbstractPluginManager.h>
#include <CoreInterface.h>
#include <Plugin.h>
#include <ViewPlugin.h>
#include <actions/Actions.h>
#include <actions/WidgetAction.h>
#include <util/DockArea.h>

#include <QDebug>
#include <QByteArray>
#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>


namespace
{
using mv::plugin::ViewPlugin;
using mv::gui::WidgetAction;

struct ViewRequest
{
    const char* kind;
    const char* title;
    ViewPlugin* dockTarget;
    mv::gui::DockAreaFlag dockArea;
    bool reuseFirst = true;
};

ViewPlugin* findOrCreateView(const ViewRequest& request)
{
    const auto kind = QString::fromUtf8(request.kind);
    auto* factory = mv::plugins().getPluginFactory(kind);
    if (!factory)
        return nullptr;

    ViewPlugin* view = nullptr;
    for (auto* instance : mv::plugins().getPluginsByFactory(factory)) {
        auto* candidate = dynamic_cast<ViewPlugin*>(instance);
        if (!candidate)
            continue;
        if (candidate->getGuiName() == QString::fromUtf8(request.title)) {
            view = candidate;
            break;
        }
        if (!view && request.reuseFirst)
            view = candidate;
    }
    if (!view)
        view = mv::plugins().requestViewPlugin(kind, request.dockTarget, request.dockArea);
    if (!view)
        return nullptr;

    view->getGuiNameAction().setString(QString::fromUtf8(request.title));
    view->getVisibleAction().setChecked(true);
    return view;
}

bool matchesActionType(const WidgetAction* action, const QString& expectedType)
{
    return action && action->getTypeString().section(QStringLiteral("::"), -1) == expectedType;
}

WidgetAction* findUniqueAction(ViewPlugin* plugin, const QString& actionName)
{
    if (!plugin)
        return nullptr;
    WidgetAction* match = nullptr;
    for (auto* action : plugin->getChildren<WidgetAction>(true)) {
        const auto location = action->getLocation(true);
        const auto suffix = QStringLiteral("/") + actionName;
        const bool nameMatches = action->text().compare(actionName, Qt::CaseInsensitive) == 0;
        const bool pathMatches = location == actionName || location.endsWith(suffix, Qt::CaseInsensitive);
        if (!nameMatches && !pathMatches)
            continue;
        if (match)
            return nullptr;
        match = action;
    }
    return match;
}

WidgetAction* findPublicAction(const QString& publicName)
{
    WidgetAction* match = nullptr;
    for (auto* action : mv::actions().getPublicActions()) {
        const auto actionName = action->text();
        if (actionName != publicName && !actionName.startsWith(publicName + QStringLiteral(" [")) &&
            !actionName.startsWith(publicName + QStringLiteral(" - ")))
            continue;
        if (match)
            return nullptr;
        match = action;
    }
    return match;
}

ViewPlugin* findExistingView(const QString& kind)
{
    auto* factory = mv::plugins().getPluginFactory(kind);
    if (!factory)
        return nullptr;
    for (auto* instance : mv::plugins().getPluginsByFactory(factory))
        if (auto* view = dynamic_cast<ViewPlugin*>(instance))
            return view;
    return nullptr;
}

bool publish(WidgetAction* action, const QString& publicName)
{
    if (!action)
        return false;
    action->setConnectionPermissionsToAll();
    if (!action->isPublished()) {
        auto* endpoint = findPublicAction(publicName);
        if (endpoint && endpoint->getTypeString() == action->getTypeString()) {
            mv::actions().connectPrivateActionToPublicAction(action, endpoint, true);
        }
        else if (!action->publish(publicName)) {
            const auto uniqueName = QStringLiteral("%1 - %2").arg(publicName, action->getId());
            if (!action->publish(uniqueName))
                return false;
        }
    }
    return action->isPublished() && action->getPublicAction();
}

}

namespace SimianViewerSetup
{
QByteArray actionConnectionsJson();

bool configureWorkspace(SimianViewerSetupPlugin* setupPlugin, QStringList& diagnostics)
{
    Q_UNUSED(setupPlugin);
    auto* simian = findOrCreateView({"Simian Viewer", "Distance map view", nullptr, mv::gui::DockAreaFlag::Right});
    if (!simian) {
        diagnostics << QStringLiteral("The Simian Viewer plugin is unavailable.");
        return false;
    }
    auto* differential = findOrCreateView({"SimianViewerPairExpCompPlugin", "Differential expression view", simian, mv::gui::DockAreaFlag::Right});
    auto* scatter1 = findOrCreateView({"Scatterplot View", "Chimp scatterplot", simian, mv::gui::DockAreaFlag::Bottom});
    auto* legend1 = findOrCreateView({"ChartLegend View", "Chimp legend", scatter1, mv::gui::DockAreaFlag::Right});
    auto* scatter2 = findOrCreateView({"Scatterplot View", "Human scatterplot", legend1, mv::gui::DockAreaFlag::Right, false});
    auto* legend2 = findOrCreateView({"ChartLegend View", "Human legend", scatter2, mv::gui::DockAreaFlag::Right, false});
    auto* multi = findOrCreateView({"SimianViewerMultExpCompPlugin", "Multi-species Expression Comparison View", differential, mv::gui::DockAreaFlag::Bottom});
    if (!differential || !scatter1 || !legend1 || !scatter2 || !legend2 || !multi) {
        diagnostics << QStringLiteral("One or more required Simian layout plugins are unavailable.");
        return false;
    }

    QCoreApplication::processEvents();
    const auto getRole = [&](std::string_view role) -> ViewPlugin* {
        if (role == "Simian") return simian;
        if (role == "DifferentialExpression") return differential;
        if (role == "MultiExpression") return multi;
        if (role == "Scatterplot1") return scatter1;
        if (role == "Scatterplot2") return scatter2;
        if (role == "Legend1") return legend1;
        if (role == "Legend2") return legend2;
        if (role == "SimianViewerPlugin" || role == "SimianViewer" || role == "DifferentialExpression") return simian;
        if (role == "ParallelBars") return findExistingView(QStringLiteral("ParallelBars"));
        if (role == "PopulationPyramid") return findExistingView(QStringLiteral("PopulationPyramid"));
        return nullptr;
    };

    QJsonParseError parseError;
    const auto manifest = QJsonDocument::fromJson(actionConnectionsJson(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !manifest.isObject() ||
        !manifest.object().value(QStringLiteral("connections")).isArray()) {
        diagnostics << QStringLiteral("The action-connection manifest is malformed: %1").arg(parseError.errorString());
        return false;
    }
    const auto rows = manifest.object().value(QStringLiteral("connections")).toArray();
    bool connectionsSucceeded = true;
    // First publish all declared endpoints so connections are independent of
    // row order and can be restored idempotently in an existing workspace.
    for (const auto& value : rows) {
        const auto row = value.toObject();
        if (row.value(QStringLiteral("direction")).toString() != QStringLiteral("Publish"))
            continue;
        auto* owner = getRole(row.value(QStringLiteral("concerned_plugin")).toString().toStdString());
        if (!owner) {
            const auto role = row.value(QStringLiteral("concerned_plugin")).toString();
            if (role == QStringLiteral("ParallelBars") || role == QStringLiteral("PopulationPyramid"))
                continue;
            diagnostics << QStringLiteral("Publisher view is unavailable: %1").arg(role);
            connectionsSucceeded = false;
            continue;
        }
        const auto actionName = row.value(QStringLiteral("action")).toString();
        auto* action = findUniqueAction(owner, actionName);
        if (!matchesActionType(action, row.value(QStringLiteral("action_type")).toString())) {
            diagnostics << QStringLiteral("Publisher action is missing, ambiguous, or has the wrong type: %1").arg(actionName);
            connectionsSucceeded = false;
            continue;
        }
        if (!publish(action, row.value(QStringLiteral("public_name")).toString())) {
            diagnostics << QStringLiteral("Could not publish action: %1").arg(actionName);
            connectionsSucceeded = false;
        }
    }

    // Some generated connection rows refer to actions owned by a source view
    // without a separate Publish row. Publish those source actions under the
    // documented names before resolving the dependent target-side links.
    for (const auto& value : rows) {
        const auto row = value.toObject();
        if (row.value(QStringLiteral("direction")).toString() != QStringLiteral("Connect"))
            continue;
        const auto publicName = row.value(QStringLiteral("public_name")).toString();
        if (findPublicAction(publicName))
            continue;
        const auto sourceRole = row.value(QStringLiteral("published_from")).toString();
        auto* source = getRole(sourceRole.toStdString());
        if (!source)
            continue;
        auto actionName = row.value(QStringLiteral("action")).toString();
        if (sourceRole == QStringLiteral("DifferentialExpression") && actionName == QStringLiteral("Chart Title")) {
            actionName = publicName.endsWith(QStringLiteral("DatasetName1"))
                ? QStringLiteral("Species1Name") : QStringLiteral("Species2Name");
        }
        auto* action = findUniqueAction(source, actionName);
        if (!action && sourceRole == QStringLiteral("DifferentialExpression"))
            action = findUniqueAction(differential, actionName);
        const auto expectedType = row.value(QStringLiteral("action_type")).toString();
        if (matchesActionType(action, expectedType) && publish(action, publicName))
            continue;
        diagnostics << QStringLiteral("Could not publish source action %1 from %2 as %3")
                           .arg(actionName, sourceRole, publicName);
        connectionsSucceeded = false;
    }

    for (const auto& value : rows) {
        const auto row = value.toObject();
        if (row.value(QStringLiteral("direction")).toString() != QStringLiteral("Connect"))
            continue;
        const auto role = row.value(QStringLiteral("concerned_plugin")).toString();
        auto* target = getRole(role.toStdString());
        if (!target && (role == QStringLiteral("ParallelBars") || role == QStringLiteral("PopulationPyramid")))
            continue;
        auto* privateAction = findUniqueAction(target, row.value(QStringLiteral("action")).toString());
        auto* publicAction = findPublicAction(row.value(QStringLiteral("public_name")).toString());
        if (!privateAction || !publicAction || !matchesActionType(privateAction, row.value(QStringLiteral("action_type")).toString()) ||
            !matchesActionType(publicAction, row.value(QStringLiteral("action_type")).toString())) {
            diagnostics << QStringLiteral("Connection endpoint is missing, ambiguous, or has the wrong action type: %1")
                               .arg(row.value(QStringLiteral("action")).toString());
            connectionsSucceeded = false;
            continue;
        }
        if (privateAction->getPublicAction() == publicAction)
            continue;
        if (privateAction->isConnectionPermissionFlagSet(WidgetAction::ConnectionPermissionFlag::ForceNone)) {
            diagnostics << QStringLiteral("Connection is denied by action: %1").arg(privateAction->getLocation(true));
            connectionsSucceeded = false;
            continue;
        }
        privateAction->setConnectionPermissionsToAll();
        if (privateAction->isConnected())
            mv::actions().disconnectPrivateActionFromPublicAction(privateAction, false);
        mv::actions().connectPrivateActionToPublicAction(privateAction, publicAction, false);
        if (!privateAction->isConnected() || privateAction->getPublicAction() != publicAction) {
            diagnostics << QStringLiteral("Core rejected connection: %1").arg(privateAction->getLocation(true));
            connectionsSucceeded = false;
        }
    }
    return connectionsSucceeded;
}
} // namespace SimianViewerSetup
