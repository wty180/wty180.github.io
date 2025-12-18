// subway_algorithm.h
#ifndef SUBWAY_ALGORITHM_H
#define SUBWAY_ALGORITHM_H

#include "graph.h"
#include <vector>
#include <string>

// 最短路径结果：路径站点列表、总距离
struct PathResult {
    std::vector<std::string> path; // 如：["站点A", "站点B", "站点C"]
    int totalDistance;             // 总距离
    bool isValid;                  // 路径是否有效（是否存在）
};

// 最短路径算法类
class SubwayAlgorithm {
public:
    // Dijkstra算法：输入图、起点、终点，返回最短路径结果
    static PathResult dijkstra(Graph& graph, const std::string& start, const std::string& end);
};

#endif // SUBWAY_ALGORITHM_H