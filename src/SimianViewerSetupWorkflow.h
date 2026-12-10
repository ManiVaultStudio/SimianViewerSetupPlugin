#pragma once

#include <QStringList>

class SimianViewerSetupPlugin;

namespace SimianViewerSetup
{
/** Opens and arranges the Simian analysis views and connects documented actions. */
bool configureWorkspace(SimianViewerSetupPlugin* setupPlugin, QStringList& diagnostics);
}
