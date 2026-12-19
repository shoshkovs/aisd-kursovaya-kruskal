#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "DynamicArray.h"

struct Edge {
    int from;
    int to;
    int weight;
};

struct AdjacentVertex {
    int vertex;
    int weight;
};

struct SpanningTree {
    DynamicArray<Edge> edges;
    int totalWeight;
};

// неориентированный взвешенный граф, хранится сразу в трёх видах
class Graph {
    DynamicArray<std::string> vertexNames_;
    DynamicArray<DynamicArray<int>> adjacencyMatrix_;
    DynamicArray<DynamicArray<AdjacentVertex>> adjacencyLists_;
    DynamicArray<DynamicArray<int>> incidenceMatrix_;
    int edgeCount_;

    void buildAdjacencyMatrix(const DynamicArray<DynamicArray<int>>& weights);
    void buildAdjacencyLists();
    void buildIncidenceMatrix();

public:
    Graph(const DynamicArray<std::string>& vertexNames,
          const DynamicArray<DynamicArray<int>>& weights);

    int vertexCount() const;
    int edgeCount() const;
    const std::string& vertexName(int vertex) const;
    int edgeWeight(int from, int to) const;
    const DynamicArray<AdjacentVertex>& neighbors(int vertex) const;

    DynamicArray<Edge> collectEdges() const;

    DynamicArray<int> breadthFirstOrder(int startVertex) const;
    DynamicArray<int> depthFirstOrder(int startVertex) const;
    bool isConnected() const;
};

bool isEdgeLess(const Edge& first, const Edge& second);
SpanningTree findMinimumSpanningTree(const Graph& graph);

#endif
