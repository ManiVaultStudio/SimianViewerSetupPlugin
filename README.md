# Simian Viewer Setup Plugin

This separate ManiVault plugin repository creates the Cytosplore Simian Viewer workspace shown below and reconnects the shared controls documented in [`docs/PLUGIN_CONNECTIONS.md`](docs/PLUGIN_CONNECTIONS.md).

![Simian Viewer target layout](docs/simian-viewer-layout.png)

## Workspace

The setup plugin reuses matching named views when possible and creates missing views:

- Simian Viewer, titled **Distance map view**
- SimianViewerPairExpCompPlugin, titled **Differential expression view**
- Two Scatterplot View instances for chimp and human embeddings
- Two ChartLegend View instances, one for each scatterplot
- SimianViewerMultExpCompPlugin, titled **Multi-species Expression Comparison View**

It docks the differential expression view beside the distance map, places the scatterplots and legends in the lower left area, and places the multi-species comparison below the differential expression view. Existing point datasets and selections remain owned by their view actions; setup does not copy or transform point data.

The setup is a one-shot workspace action. When required plugin factories are unavailable, it logs the missing dependencies and leaves the setup view visible so the user can retry after enabling them. On success it hides and destroys only its temporary setup instance; the configured analysis views remain open.

## Build and tests

Requires CMake 3.22 or newer, C++20, Qt 6.2+, and a ManiVault build exporting Core, PointData, and ClusterData CMake targets.

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Path/To/ManiVault/Release" -DManiVault_INSTALL_DIR="C:/Path/To/ManiVault" -DMV_BUILD_TESTING=ON
cmake --build build --config Release --target SimianViewerSetupPlugin
ctest --test-dir build -C Release -R SimianViewerSetupPluginUnitGTest --output-on-failure
```

## Repository layout

- `src/SimianViewerSetupPlugin.*` implements the one-shot ManiVault view plugin.
- `src/SimianViewerSetupWorkflow.*` creates the dock layout and binds shared actions.
- `docs/` contains the supplied workflow action map and target layout screenshot.
- `tests/` contains the setup plan regression tests, registered with CTest.

## License

Licensed under the GNU Lesser General Public License, version 3.0. See [`LICENSE`](LICENSE).
