#pragma once

#include <ViewPlugin.h>

class QLabel;
class QPushButton;

class SimianViewerSetupPlugin final : public mv::plugin::ViewPlugin
{
    Q_OBJECT

public:
    explicit SimianViewerSetupPlugin(const mv::plugin::PluginFactory* factory);
    void init() override;

private:
    void runSetup();

    QLabel* _statusLabel = nullptr;
    QPushButton* _setupButton = nullptr;
    bool _setupRunning = false;
};

class SimianViewerSetupPluginFactory final : public mv::plugin::ViewPluginFactory
{
    Q_OBJECT
    Q_INTERFACES(mv::plugin::ViewPluginFactory mv::plugin::PluginFactory)
    Q_PLUGIN_METADATA(IID "org.manivault.SimianViewerSetupPlugin" FILE "../PluginInfo.json")

public:
    SimianViewerSetupPluginFactory();
    mv::plugin::ViewPlugin* produce() override;
    mv::DataTypes supportedDataTypes() const override;
    mv::gui::PluginTriggerActions getPluginTriggerActions(const mv::Datasets& datasets) const override;
};
