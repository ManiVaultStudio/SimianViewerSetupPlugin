#include "SimianViewerSetupPlugin.h"

#include "SimianViewerSetupWorkflow.h"
#include "QtTooltipKit.h"

#include <CoreInterface.h>
#include <actions/Actions.h>
#include <util/StyledIcon.h>

#include <QDebug>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

SimianViewerSetupPlugin::SimianViewerSetupPlugin(const mv::plugin::PluginFactory* factory) :
    ViewPlugin(factory)
{
    auto* layout = new QVBoxLayout(&getWidget());
    _statusLabel = new QLabel(QStringLiteral("Arrange the Simian analysis views and connect their shared controls."), &getWidget());
    _statusLabel->setWordWrap(true);
    _setupButton = new QPushButton(QStringLiteral("Set up Simian workspace"), &getWidget());
    _setupButton->setIcon(mv::util::StyledIcon("table-columns"));
    qttooltipkit::set(*_setupButton, tr("Set up Simian workspace"),
        tr("Create the Simian analysis layout and connect the shared view controls."));
    layout->addWidget(_statusLabel);
    layout->addWidget(_setupButton);
    layout->addStretch(1);
    connect(_setupButton, &QPushButton::clicked, this, &SimianViewerSetupPlugin::runSetup);
}

void SimianViewerSetupPlugin::init()
{
    QTimer::singleShot(0, this, &SimianViewerSetupPlugin::runSetup);
}

void SimianViewerSetupPlugin::runSetup()
{
    if (_setupRunning)
        return;
    _setupRunning = true;
    _setupButton->setEnabled(false);
    _statusLabel->setText(QStringLiteral("Creating views and connecting actions…"));

    QStringList diagnostics;
    if (!SimianViewerSetup::configureWorkspace(this, diagnostics)) {
        for (const auto& diagnostic : diagnostics)
            qWarning() << "Simian Viewer setup:" << diagnostic;
        _statusLabel->setText(QStringLiteral("Setup could not complete. Check the application log, enable the listed plugins, then retry."));
        _setupRunning = false;
        _setupButton->setEnabled(true);
        return;
    }

    for (const auto& diagnostic : diagnostics)
        qWarning() << "Simian Viewer setup:" << diagnostic;
    getVisibleAction().setChecked(false);
    mv::plugins().destroyPlugin(this);
}

SimianViewerSetupPluginFactory::SimianViewerSetupPluginFactory()
{
    setIconByName("table-columns");
    getPluginMetadata().setDescription("Arranges the Simian Viewer analysis workspace and links its shared controls.");
    getPluginMetadata().setSummary("Creates the Simian Viewer layout shown in the setup documentation.");
    getPluginMetadata().setCopyrightHolder({ "BioVault (Biomedical Visual Analytics Unit LUMC - TU Delft)" });
    getPluginMetadata().setLicenseText("This plugin is distributed under the [LGPL v3.0](https://www.gnu.org/licenses/lgpl-3.0.en.html) license.");
    setAllowPluginCreationFromStandardGui(true);
}

mv::plugin::ViewPlugin* SimianViewerSetupPluginFactory::produce()
{
    return new SimianViewerSetupPlugin(this);
}

mv::DataTypes SimianViewerSetupPluginFactory::supportedDataTypes() const
{
    return {};
}

mv::gui::PluginTriggerActions SimianViewerSetupPluginFactory::getPluginTriggerActions(const mv::Datasets& datasets) const
{
    Q_UNUSED(datasets);
    return {};
}
