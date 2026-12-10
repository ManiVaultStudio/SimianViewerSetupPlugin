#include <gtest/gtest.h>

#include <array>
#include <fstream>
#include <iterator>
#include <regex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
using JsonObject = std::unordered_map<std::string, std::string>;

std::string readFile(const char* path)
{
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return {};
    return {std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}

std::vector<JsonObject> readConnections()
{
    const auto json = readFile(SIMIAN_ACTION_CONNECTIONS_FILE);
    const std::regex objectExpression(R"(\{[^{}]*\})");
    const std::regex fieldExpression(R"json("([^"]+)"\s*:\s*"((?:\\.|[^"\\])*)")json");
    std::vector<JsonObject> rows;
    for (auto object = std::sregex_iterator(json.begin(), json.end(), objectExpression);
         object != std::sregex_iterator(); ++object) {
        const auto text = object->str();
        // The outer document contains the connections array; only its row
        // objects have string fields matching this expression.
        JsonObject row;
        for (auto field = std::sregex_iterator(text.begin(), text.end(), fieldExpression);
             field != std::sregex_iterator(); ++field)
            row.emplace((*field)[1].str(), (*field)[2].str());
        if (!row.empty())
            rows.emplace_back(std::move(row));
    }
    return rows;
}

std::string trim(std::string value)
{
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

std::vector<std::array<std::string, 7>> readConnectionDocumentRows()
{
    std::vector<std::array<std::string, 7>> rows;
    const auto document = readFile(SIMIAN_CONNECTIONS_DOC_FILE);
    std::size_t lineStart = 0;
    while (lineStart <= document.size()) {
        const auto lineEnd = document.find('\n', lineStart);
        const auto line = document.substr(lineStart, lineEnd == std::string::npos
            ? std::string::npos : lineEnd - lineStart);
        const auto trimmed = trim(line);
        if (trimmed.size() >= 2 && trimmed.front() == '|') {
            std::array<std::string, 7> cells;
            std::size_t cellStart = 1;
            std::size_t cellCount = 0;
            while (cellStart <= trimmed.size() && cellCount < cells.size()) {
                const auto cellEnd = trimmed.find('|', cellStart);
                if (cellEnd == std::string::npos)
                    break;
                cells[cellCount++] = trim(trimmed.substr(cellStart, cellEnd - cellStart));
                cellStart = cellEnd + 1;
            }
            if (cellCount == cells.size() && cells[0] != "Published from" && cells[0] != "---")
                rows.emplace_back(std::move(cells));
        }
        if (lineEnd == std::string::npos)
            break;
        lineStart = lineEnd + 1;
    }
    return rows;
}

const std::string& value(const JsonObject& object, const std::string& key)
{
    static const std::string empty;
    const auto it = object.find(key);
    return it == object.end() ? empty : it->second;
}
}

TEST(SimianViewerSetupWorkflow, ConnectionManifestContainsAllSuppliedRows)
{
    const auto connections = readConnections();
    ASSERT_EQ(connections.size(), 65);
    std::array<int, 2> directions{};
    for (const auto& row : connections) {
        EXPECT_FALSE(value(row, "published_from").empty());
        EXPECT_FALSE(value(row, "action_type").empty());
        EXPECT_FALSE(value(row, "action").empty());
        EXPECT_FALSE(value(row, "public_name").empty());
        EXPECT_FALSE(value(row, "concerned_plugin").empty());
        if (value(row, "direction") == "Publish")
            ++directions[0];
        else if (value(row, "direction") == "Connect")
            ++directions[1];
        else
            ADD_FAILURE() << "Unexpected direction: " << value(row, "direction");
    }
    EXPECT_GT(directions[0], 0);
    EXPECT_GT(directions[1], 0);
}

TEST(SimianViewerSetupWorkflow, ManifestSchemaAndDirectionCountsRemainStable)
{
    const auto json = readFile(SIMIAN_ACTION_CONNECTIONS_FILE);
    const std::regex schemaExpression(R"("schema_version"\s*:\s*(\d+))");
    std::smatch schemaMatch;
    ASSERT_TRUE(std::regex_search(json, schemaMatch, schemaExpression));
    EXPECT_EQ(std::stoi(schemaMatch[1].str()), 1);

    int publishCount = 0;
    int connectCount = 0;
    for (const auto& row : readConnections()) {
        publishCount += value(row, "direction") == "Publish";
        connectCount += value(row, "direction") == "Connect";
    }
    EXPECT_EQ(publishCount, 21);
    EXPECT_EQ(connectCount, 44);
}

TEST(SimianViewerSetupWorkflow, ManifestContainsTheExpectedViewLinkFamilies)
{
    const auto connections = readConnections();
    ASSERT_EQ(connections.size(), 65);
    bool hasScatterplotControls = false;
    bool hasLegendBindings = false;
    bool hasDifferentialExpressionBindings = false;
    for (const auto& row : connections) {
        const auto& plugin = value(row, "concerned_plugin");
        hasScatterplotControls |= plugin == "Scatterplot1" || plugin == "Scatterplot2";
        hasLegendBindings |= plugin == "ChartLegend1" || plugin == "ChartLegend2";
        hasDifferentialExpressionBindings |= value(row, "public_name").starts_with(
            "Cluster Differential Expression 1::");
    }
    EXPECT_TRUE(hasScatterplotControls);
    EXPECT_TRUE(hasLegendBindings);
    EXPECT_TRUE(hasDifferentialExpressionBindings);
}

TEST(SimianViewerSetupWorkflow, ManifestMatchesEverySuppliedConnectionRow)
{
    const auto connections = readConnections();
    const auto documentRows = readConnectionDocumentRows();
    ASSERT_EQ(connections.size(), documentRows.size());

    constexpr std::array<const char*, 7> fields = {
        "published_from", "action_type", "action", "source_action",
        "public_name", "direction", "concerned_plugin"
    };
    for (std::size_t rowIndex = 0; rowIndex < documentRows.size(); ++rowIndex)
        for (std::size_t fieldIndex = 0; fieldIndex < fields.size(); ++fieldIndex)
            EXPECT_EQ(value(connections[rowIndex], fields[fieldIndex]), documentRows[rowIndex][fieldIndex]);
}
