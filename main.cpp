#include <cstdlib>
#include <iostream>
#include <string>
#include "DynamicArray.h"
#include "MergeSort.h"
#include "graph.h"

const int MAX_WEIGHT = 1023;

struct GraphInput {
    DynamicArray<std::string> lines;
    DynamicArray<std::string> vertexNames;
    DynamicArray<DynamicArray<int>> weights;
};

bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\v' || ch == '\f';
}

DynamicArray<std::string> splitBySpaces(const std::string& line) {
    DynamicArray<std::string> words;
    std::string word = "";
    for (int i = 0; i < (int)line.size(); i++) {
        if (isSpace(line[i])) {
            if (!word.empty()) {
                words.pushBack(word);
                word = "";
            }
        } else {
            word += line[i];
        }
    }
    if (!word.empty()) {
        words.pushBack(word);
    }
    return words;
}

bool parseWeight(const std::string& token, int& weight) {
    weight = 0;
    for (int i = 0; i < (int)token.size(); i++) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        weight = weight * 10 + (token[i] - '0');
        if (weight > MAX_WEIGHT) {
            return false;
        }
    }
    return true;
}

bool readVertexNames(GraphInput& input, std::string& error) {
    std::string line;
    if (!std::getline(std::cin, line)) {
        error = "empty input";
        return false;
    }
    input.lines.pushBack(line);
    input.vertexNames = splitBySpaces(line);
    if (input.vertexNames.empty()) {
        error = "empty input";
        return false;
    }
    for (int i = 0; i < input.vertexNames.size(); i++) {
        for (int j = i + 1; j < input.vertexNames.size(); j++) {
            if (input.vertexNames[i] == input.vertexNames[j]) {
                error = "duplicate vertex: " + input.vertexNames[i];
                return false;
            }
        }
    }
    return true;
}

// сначала читаем все строки матрицы, потом разбираем их по порядку
bool readWeights(GraphInput& input, std::string& error) {
    int count = input.vertexNames.size();
    DynamicArray<std::string> rows;
    std::string line;
    while (rows.size() < count && std::getline(std::cin, line)) {
        rows.pushBack(line);
    }
    if (rows.size() < count) {
        error = "invalid matrix";
        return false;
    }

    for (int i = 0; i < count; i++) {
        input.lines.pushBack(rows[i]);
        DynamicArray<std::string> tokens = splitBySpaces(rows[i]);
        if (tokens.size() != count) {
            error = "invalid matrix";
            return false;
        }
        DynamicArray<int> row;
        for (int j = 0; j < count; j++) {
            int weight;
            if (!parseWeight(tokens[j], weight)) {
                error = "invalid weight: " + tokens[j];
                return false;
            }
            row.pushBack(weight);
        }
        input.weights.pushBack(row);
    }
    return true;
}

bool isStringLess(const std::string& first, const std::string& second) {
    return first < second;
}

DynamicArray<std::string> formatTreeEdges(const Graph& graph, const SpanningTree& tree) {
    DynamicArray<std::string> lines;
    for (int i = 0; i < tree.edges.size(); i++) {
        std::string first = graph.vertexName(tree.edges[i].from);
        std::string second = graph.vertexName(tree.edges[i].to);
        if (second < first) {
            std::string temp = first;
            first = second;
            second = temp;
        }
        lines.pushBack(first + " " + second);
    }
    mergeSort(lines, isStringLess);
    return lines;
}

void printResult(const GraphInput& input, const DynamicArray<std::string>& edgeLines, int totalWeight) {
    for (int i = 0; i < input.lines.size(); i++) {
        std::cout << input.lines[i] << "\n";
    }
    std::cout << "\n";
    for (int i = 0; i < edgeLines.size(); i++) {
        std::cout << edgeLines[i] << "\n";
    }
    std::cout << totalWeight << std::endl;
}

int main() {
    constexpr int EXIT_FAIL = 1;
    GraphInput input;
    std::string error;

    if (!readVertexNames(input, error) || !readWeights(input, error)) {
        std::cerr << "Error: " << error << std::endl;
        return EXIT_FAIL;
    }

    Graph graph(input.vertexNames, input.weights);
    if (!graph.isConnected()) {
        std::cerr << "Error: graph is disconnected" << std::endl;
        return EXIT_FAIL;
    }

    SpanningTree tree = findMinimumSpanningTree(graph);
    printResult(input, formatTreeEdges(graph, tree), tree.totalWeight);
    return EXIT_SUCCESS;
}
