#include "graph.h"

#include "DisjointSetUnion.h"
#include "MergeSort.h"
#include "Queue.h"
#include "Stack.h"

Graph::Graph(const DynamicArray<std::string>& vertexNames,
             const DynamicArray<DynamicArray<int>>& weights)
    : vertexNames_(vertexNames), edgeCount_(0) {
    buildAdjacencyMatrix(weights);
    buildAdjacencyLists();
    buildIncidenceMatrix();
}

// берём только верхний треугольник и отражаем его, чтобы матрица была симметричной
void Graph::buildAdjacencyMatrix(const DynamicArray<DynamicArray<int>>& weights) {
    int count = vertexNames_.size();
    for (int i = 0; i < count; i++) {
        adjacencyMatrix_.pushBack(DynamicArray<int>(count, 0));
    }
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            adjacencyMatrix_[i][j] = weights[i][j];
            adjacencyMatrix_[j][i] = weights[i][j];
            if (weights[i][j] > 0) {
                edgeCount_++;
            }
        }
    }
}

void Graph::buildAdjacencyLists() {
    int count = vertexCount();
    for (int i = 0; i < count; i++) {
        DynamicArray<AdjacentVertex> list;
        for (int j = 0; j < count; j++) {
            if (adjacencyMatrix_[i][j] > 0) {
                list.pushBack(AdjacentVertex{j, adjacencyMatrix_[i][j]});
            }
        }
        adjacencyLists_.pushBack(list);
    }
}

// столбец = ребро, в строках его концов записан вес ребра
void Graph::buildIncidenceMatrix() {
    int count = vertexCount();
    for (int i = 0; i < count; i++) {
        incidenceMatrix_.pushBack(DynamicArray<int>(edgeCount_, 0));
    }
    int column = 0;
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (adjacencyMatrix_[i][j] > 0) {
                incidenceMatrix_[i][column] = adjacencyMatrix_[i][j];
                incidenceMatrix_[j][column] = adjacencyMatrix_[i][j];
                column++;
            }
        }
    }
}

int Graph::vertexCount() const {
    return vertexNames_.size();
}

int Graph::edgeCount() const {
    return edgeCount_;
}

const std::string& Graph::vertexName(int vertex) const {
    return vertexNames_[vertex];
}

int Graph::edgeWeight(int from, int to) const {
    return adjacencyMatrix_[from][to];
}

const DynamicArray<AdjacentVertex>& Graph::neighbors(int vertex) const {
    return adjacencyLists_[vertex];
}

DynamicArray<Edge> Graph::collectEdges() const {
    DynamicArray<Edge> edges;
    for (int column = 0; column < edgeCount_; column++) {
        Edge edge = {-1, -1, 0};
        for (int vertex = 0; vertex < vertexCount(); vertex++) {
            int weight = incidenceMatrix_[vertex][column];
            if (weight == 0) {
                continue;
            }
            if (edge.from == -1) {
                edge.from = vertex;
            } else {
                edge.to = vertex;
            }
            edge.weight = weight;
        }
        edges.pushBack(edge);
    }
    return edges;
}

DynamicArray<int> Graph::breadthFirstOrder(int startVertex) const {
    DynamicArray<int> order;
    DynamicArray<bool> visited(vertexCount(), false);
    Queue<int> queue;

    visited[startVertex] = true;
    queue.push(startVertex);
    while (!queue.empty()) {
        int current = queue.pop();
        order.pushBack(current);
        const DynamicArray<AdjacentVertex>& adjacent = neighbors(current);
        for (int i = 0; i < adjacent.size(); i++) {
            int next = adjacent[i].vertex;
            if (!visited[next]) {
                visited[next] = true;
                queue.push(next);
            }
        }
    }
    return order;
}

DynamicArray<int> Graph::depthFirstOrder(int startVertex) const {
    DynamicArray<int> order;
    DynamicArray<bool> visited(vertexCount(), false);
    Stack<int> stack;

    stack.push(startVertex);
    while (!stack.empty()) {
        int current = stack.pop();
        if (visited[current]) {
            continue;
        }
        visited[current] = true;
        order.pushBack(current);
        const DynamicArray<AdjacentVertex>& adjacent = neighbors(current);
        // кладём соседей с конца, чтобы первым достался сосед с меньшим номером
        for (int i = adjacent.size() - 1; i >= 0; i--) {
            if (!visited[adjacent[i].vertex]) {
                stack.push(adjacent[i].vertex);
            }
        }
    }
    return order;
}

// оба обхода из вершины 0 должны дойти до всех вершин
bool Graph::isConnected() const {
    int count = vertexCount();
    if (count == 0) {
        return false;
    }
    return breadthFirstOrder(0).size() == count && depthFirstOrder(0).size() == count;
}

bool isEdgeLess(const Edge& first, const Edge& second) {
    if (first.weight != second.weight) {
        return first.weight < second.weight;
    }
    if (first.from != second.from) {
        return first.from < second.from;
    }
    return first.to < second.to;
}

SpanningTree findMinimumSpanningTree(const Graph& graph) {
    DynamicArray<Edge> edges = graph.collectEdges();
    mergeSort(edges, isEdgeLess);

    SpanningTree tree;
    tree.totalWeight = 0;
    DisjointSetUnion components(graph.vertexCount());

    for (int i = 0; i < edges.size(); i++) {
        if (tree.edges.size() == graph.vertexCount() - 1) {
            break;
        }
        // ребро берём, только если его концы ещё в разных компонентах
        if (components.unite(edges[i].from, edges[i].to)) {
            tree.edges.pushBack(edges[i]);
            tree.totalWeight += edges[i].weight;
        }
    }
    return tree;
}
