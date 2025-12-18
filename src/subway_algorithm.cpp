#include "subway_algorithm.h"
#include <queue>
#include <unordered_map>
#include <algorithm>

// Dijkstra算法实现
PathResult SubwayAlgorithm::dijkstra(Graph& graph, const std::string& start, const std::string& end) {
    PathResult result;
    result.isValid = false;
    result.totalDistance = 0;

    // 检查起点/终点是否存在
    int startId = graph.getStationId(start);
    int endId = graph.getStationId(end);
    if (startId == -1 || endId == -1) return result;
    if (startId == endId) { // 起点终点相同
        result.path = {start};
        result.totalDistance = 0;
        result.isValid = true;
        return result;
    }

    int vertexCount = graph.getVertexCount();
    // 距离数组：dist[id]表示从起点到id的最短距离，初始为无穷大
    std::vector<int> dist(vertexCount, INT_MAX);
    // 前驱数组：prev[id]表示到达id的前一个顶点ID
    std::vector<int> prev(vertexCount, -1);
    // 已访问标记
    std::vector<bool> visited(vertexCount, false);

    // 优先队列：<距离, 顶点ID>，小顶堆（默认大顶堆，需反向）
    std::priority_queue<std::pair<int, int>, 
                        std::vector<std::pair<int, int>>, 
                        std::greater<std::pair<int, int>>> pq;

    // 初始化起点
    dist[startId] = 0;
    pq.push({0, startId});

    while (!pq.empty()) {
        auto [curDist, u] = pq.top();
        pq.pop();

        if (visited[u]) continue; // 已处理过，跳过
        visited[u] = true;

        if (u == endId) break; // 找到终点，提前退出

        // 遍历u的邻接边
        std::vector<Edge> edges = graph.getAdjEdges(u);
        for (const Edge& e : edges) {
            int v = e.to;
            int weight = e.weight;

            // 松弛操作：如果经过u到v的距离更短
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    // 检查终点是否可达
    if (dist[endId] == INT_MAX) return result;

    // 回溯前驱数组，生成路径
    std::vector<int> pathIds;
    for (int cur = endId; cur != -1; cur = prev[cur]) {
        pathIds.push_back(cur);
    }
    std::reverse(pathIds.begin(), pathIds.end()); // 反转得到正序路径

    // 转换为站点名称
    for (int id : pathIds) {
        result.path.push_back(graph.getStationName(id));
    }
    result.totalDistance = dist[endId];
    result.isValid = true;

    return result;
}