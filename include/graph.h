// graph.h
#ifndef GRAPH_H
#define GRAPH_H

#include <unordered_map>
#include <vector>
#include <string>
#include <climits>

// 边结构体：目标站点ID、距离
struct Edge {
    int to;
    int weight; // 站点间距离
    Edge(int t, int w) : to(t), weight(w) {}
};

// 图类：封装站点（顶点）、边的增删改查
class Graph {
private:
    // 站点名 -> 顶点ID（映射，方便按名称查找）
    std::unordered_map<std::string, int> name2id;
    // 顶点ID -> 站点名（反向映射）
    std::vector<std::string> id2name;
    // 邻接表：每个顶点对应的边列表
    std::vector<std::vector<Edge>> adj;

    // 辅助：检查站点是否存在
    bool hasStation(const std::string& name);

public:
    // 增：添加站点（返回是否成功）
    bool addStation(const std::string& name);
    // 增：添加边（两个站点+距离，返回是否成功）
    bool addEdge(const std::string& from, const std::string& to, int weight);
    // 删：删除站点（及关联边，返回是否成功）
    bool removeStation(const std::string& name);
    // 查：按名称找顶点ID（不存在返回-1）
    int getStationId(const std::string& name);
    // 查：按ID找站点名称（不存在返回空串）
    std::string getStationName(int id);
    // 查：获取所有站点
    std::vector<std::string> getAllStations();
    // 查：获取邻接边
    std::vector<Edge> getAdjEdges(int id);
    // 查：获取图的顶点数
    int getVertexCount();
    // 新增：清空图的所有数据
    bool clear();
};

#endif // GRAPH_H