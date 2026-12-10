# Cytosplore Simian Viewer Plugin Connections

This reference lists the ManiVault actions published by the Simian Viewer plugins and the connections between views.

## Published actions

| Published from | Action type | Target action | Source action | Published name | Direction | Concerned plugin |
| --- | --- | --- | --- | --- | --- | --- |
| DifferentialExpression   | TriggerAction   | CalculateDifferentialExpression |          | Cluster Differential Expression 1::CalculateDifferentialExpression | Connect | SimianViewerPlugin |
| DifferentialExpression   | VariantAction   | TableViewLeftSideInfo           |          | Cluster Differential Expression 1::TableViewLeftSideInfo  | Connect | SimianViewerPlugin |
| DifferentialExpression   | VariantAction   | InvokeMethods                   |          | Cluster Differential Expression 1::InvokeMethods          | Connect | SimianViewerPlugin |
| DifferentialExpression   | DatasetPickerAction | Cross-species Dataset1         |          | Cluster Differential Expression 1::Dataset1               | Connect | SimianViewerPlugin |
| DifferentialExpression   | DatasetPickerAction | Cross-species Dataset2         |          | Cluster Differential Expression 1::Dataset2               | Connect | SimianViewerPlugin |
| DifferentialExpression   | StringAction    | Species1Name                    |          | Cluster Differential Expression 1::DatasetName1           | Connect | SimianViewerPlugin |
| DifferentialExpression   | StringAction    | Species2Name                    |          | Cluster Differential Expression 1::DatasetName2           | Connect | SimianViewerPlugin |
| DifferentialExpression   | OptionsAction   | Select cross-species Clusters1  |          | Cluster Differential Expression 1::SelectClusters1        | Connect | SimianViewerPlugin |
| DifferentialExpression   | OptionsAction   | Select cross-species Clusters2  |          | Cluster Differential Expression 1::SelectClusters2        | Connect | SimianViewerPlugin |
| DifferentialExpression   | StringAction    | Har-Hcondel IntoText            |          | Cluster Differential Expression 1::IntoText               | Connect | SimianViewerPlugin |
| SimianViewer             | OptionAction    | Scatterplot color control       |          | Simian::ScatterplotColorControl                            | Publish | SimianViewerPlugin |
| SimianViewer             | ColorAction     | Selection color                 |          | Simian::SelectionColor                                     | Publish | SimianViewerPlugin |
| SimianViewer             | StringAction    | Selected Crossspecies Cluster   |          | Simian::SelectedCrossspeciesCluster                        | Publish | SimianViewerPlugin |
| SimianViewer             | DatasetPickerAction | ScatterplotView1Color          |          | Simian::ScatterplotView1Color                              | Publish | SimianViewerPlugin |
| SimianViewer             | DatasetPickerAction | ScatterplotView1Position       |          | Simian::ScatterplotView1Position                           | Publish | SimianViewerPlugin |
| SimianViewer             | DatasetPickerAction | ScatterplotView2Color          |          | Simian::ScatterplotView2Color                              | Publish | SimianViewerPlugin |
| SimianViewer             | DatasetPickerAction | ScatterplotView2Position       |          | Simian::ScatterplotView2Position                           | Publish | SimianViewerPlugin |
| SimianViewer             | OptionAction    | Neighborhood                    |          | Simian::Neighborhood                                       | Publish | SimianViewerPlugin |
| SimianViewer             | ToggleAction    | ParallelBarPluginVisibility     |          | Simian::ParallelBarsVisibility                             | Publish | SimianViewerPlugin |
| SimianViewer             | DatasetPickerAction | DE Dataset1                    |          | Simian::DE Dataset1                                        | Publish | SimianViewerPlugin |
| SimianViewer             | DatasetPickerAction | DE Dataset2                    |          | Simian::DE Dataset2                                        | Publish | SimianViewerPlugin |
| SimianViewer             | ToggleAction    | PopPyramidPluginVisibility      |          | Simian::PopPyramidVisibility                               | Publish | SimianViewerPlugin |
| SimianViewer             | ColorAction     | Selection color                 |          | Simian::SelectionColor                                     | Connect | ParallelBars       |
| SimianViewer             | StringAction    | Selected CrossSpecies Cluster   |          | Simian::SelectedCrossspeciesCluster                        | Connect | ParallelBars       |
| SimianViewer             | OptionAction    | Neighborhood                    |          | Simian::Neighbhorhood                                      | Connect | ParallelBars       |
| DifferentialExpression   | StringAction    | SelectedID                      |          | Cluster Differential Expression 1::LastSelectedId         | Connect | ParallelBars       |
| DifferentialExpression   | StringAction    | Species1Name                    |          | Cluster Differential Expression 1::DatasetName1           | Connect | ParallelBars       |
| DifferentialExpression   | StringAction    | Species2Name                    |          | Cluster Differential Expression 1::DatasetName2           | Connect | ParallelBars       |
| SimianViewer             | DatasetPickerAction | DE Dataset1                    |          | Simian::DE Dataset1                                        | Connect | ParallelBars       |
| SimianViewer             | DatasetPickerAction | DE Dataset2                    |          | Simian::DE Dataset2                                        | Connect | ParallelBars       |
| SimianViewer             | ToggleAction    | Visible                         |          | Simian::ParallelBarsVisibility                             | Connect | ParallelBars       |
| SimianViewer             | ColorAction     | Selection color                 |          | Simian::SelectionColor                                     | Connect | PopulationPyramid  |
| SimianViewer             | StringAction    | Selected CrossSpecies Cluster   |          | Simian::SelectedCrossspeciesCluster                        | Connect | PopulationPyramid  |
| SimianViewer             | DatasetPickerAction | DE Dataset1                    |          | Simian::DE Dataset1                                        | Connect | PopulationPyramid  |
| SimianViewer             | DatasetPickerAction | DE Dataset2                    |          | Simian::DE Dataset2                                        | Connect | PopulationPyramid  |
| DifferentialExpression   | StringAction    | SelectedID                      |          | Cluster Differential Expression 1::LastSelectedId         | Connect | PopulationPyramid  |
| DifferentialExpression   | StringAction    | Species1Name                    |          | Cluster Differential Expression 1::DatasetName1           | Connect | PopulationPyramid  |
| DifferentialExpression   | StringAction    | Species2Name                    |          | Cluster Differential Expression 1::DatasetName2           | Connect | PopulationPyramid  |
| SimianViewer             | ToggleAction    | Visible                         |          | Simian::PopPyramidVisibility                               | Connect | PopulationPyramid  |
| SimianViewer             | DatasetPickerAction | Settings/Datasets/Color         |          | Simian::ScatterplotView1Color                              | Connect | Scatterplot1       |
| SimianViewer             | DatasetPickerAction | Settings/Datasets/Position      |          | Simian::ScatterplotView1Position                           | Connect | Scatterplot1       |
| Scatterplot1             | ColorAction     | Settings/Coloring/1D Color map/Current color map |          | Scatterplot::1DColormap                                    | Publish | Scatterplot1       |
| Scatterplot1             | ScalarAction    | Settings/Plot/Point/Point Size  |          | Scatterplot::PointSize                                     | Publish | Scatterplot1       |
| Scatterplot1             | ScalarAction    | Settings/Plot/Point/Point opacity |          | Scatterplot::PointOpacity                                  | Publish | Scatterplot1       |
| SimianViewer             | OptionsAction   | Scatterplot Expression color control |          | Simian::ScatterplotColorControl                            | Connect | Scatterplot1       |
| SimianViewer             | ColorAction     | Settings/Selection/Point Selection/Color |          | Simian::SelectionColor                                     | Connect | Scatterplot1       |
| Scatterplot1             | ScalarAction    | Focus Selection                 |          | Scatterplot::FocusSelection                                | Publish | Scatterplot1       |
| Scatterplot1             | ScalarAction    | Settings/Selection/Opacity      |          | Scatterplot::SelectionOpacity                              | Publish | Scatterplot1       |
| SimianViewer             | DatasetPickerAction | Cluster dataset                |          | Simian::ScatterplotView1Color                              | Publish | ChartLegend1       |
| Scatterplot1             | StringAction    | Color map                       |          | Scatterplot::1DColormap                                    | Publish | ChartLegend1       |
| SimianViewer             | StringAction    | Cluster Selection String        |          | Simian::SelectedCrossspeciesCluster                        | Publish | ChartLegend1       |
| DifferentialExpression   | StringAction    | Chart Title                     |          | Cluster Differential Expression 1::DatasetName1           | Publish | ChartLegend1       |
| SimianViewer             | DatasetPickerAction | Settings/Datasets/Color         |          | Simian::ScatterplotView2Color                              | Connect | Scatterplot2       |
| SimianViewer             | DatasetPickerAction | Settings/Datasets/Position      |          | Simian::ScatterplotView2Position                           | Connect | Scatterplot2       |
| Scatterplot1             | ColorAction     | Settings/Coloring/1D Color map/Current color map |          | Scatterplot::1DColormap                                    | Connect | Scatterplot2       |
| Scatterplot1             | ScalarAction    | Settings/Plot/Point/Point Size  |          | Scatterplot::PointSize                                     | Connect | Scatterplot2       |
| Scatterplot1             | ScalarAction    | Settings/Plot/Point/Point opacity |          | Scatterplot::PointOpacity                                  | Connect | Scatterplot2       |
| SimianViewer             | OptionsAction   | Scatterplot Expression color control |          | Simian::ScatterplotColorControl                            | Connect | Scatterplot2       |
| SimianViewer             | ColorAction     | Settings/Selection/Point Selection/Color |          | Simian::SelectionColor                                     | Connect | Scatterplot2       |
| Scatterplot1             | ScalarAction    | Focus Selection                 |          | Scatterplot::FocusSelection                                | Connect | Scatterplot2       |
| Scatterplot1             | ScalarAction    | Settings/Selection/Opacity      |          | Scatterplot::SelectionOpacity                              | Connect | Scatterplot2       |
| SimianViewer             | DatasetPickerAction | Cluster dataset                |          | Simian::ScatterplotView2Color                              | Connect | ChartLegend2       |
| Scatterplot1             | StringAction    | Color map                       |          | Scatterplot::1DColormap                                    | Connect | ChartLegend2       |
| SimianViewer             | StringAction    | Cluster Selection String        |          | Simian::SelectedCrossspeciesCluster                        | Connect | ChartLegend2       |
| DifferentialExpression   | StringAction    | Chart Title                     |          | Cluster Differential Expression 1::DatasetName2           | Connect | ChartLegend2       |
