#include "graph.h"
#include <algorithm>

// 检查站点是否存在
bool Graph::hasStation(const std::string& name) {
    return name2id.find(name) != name2id.end();
}

// 添加站点
bool Graph::addStation(const std::string& name) {
    if (hasStation(name)) return false; // 重复站点添加失败
    int newId = id2name.size();
    name2id[name] = newId;
    id2name.push_back(name);
    adj.emplace_back(); // 新增顶点的邻接边列表为空
    return true;
}

// 添加边（两个站点+距离）
bool Graph::addEdge(const std::string& from, const std::string& to, int weight) {
    if (!hasStation(from) || !hasStation(to) || weight <= 0) return false;
    int fromId = name2id[from];
    int toId = name2id[to];
    // 检查边是否已存在（避免重复添加）
    for (const Edge& e : adj[fromId]) {
        if (e.to == toId) return false;
    }
    adj[fromId].emplace_back(toId, weight);
    adj[toId].emplace_back(fromId, weight); // 地铁线路是双向的，添加反向边
    return true;
}

// 删除站点（及关联边）
bool Graph::removeStation(const std::string& name) {
    if (!hasStation(name)) return false;
    int delId = name2id[name];
    // 1. 删除反向映射和名称映射
    id2name.erase(id2name.begin() + delId);
    name2id.erase(name);
    // 2. 更新所有站点的ID（因为删除了一个顶点，后续ID需前移）
    for (auto& pair : name2id) {
        if (pair.second > delId) {
            pair.second--;
        }
    }
    // 3. 删除邻接表中该顶点的边
    adj.erase(adj.begin() + delId);
    // 4. 删除所有顶点指向该顶点的边
    for (auto& edges : adj) {
        edges.erase(std::remove_if(edges.begin(), edges.end(), 
            [delId](const Edge& e) { return e.to == delId; }), edges.end());
        // 更新边的toId（因为后续顶点ID前移）
        for (Edge& e : edges) {
            if (e.to > delId) {
                e.to--;
            }
        }
    }
    return true;
}

// 按名称找顶点ID
int Graph::getStationId(const std::string& name) {
    if (!hasStation(name)) return -1;
    return name2id[name];
}

// 按ID找站点名称
std::string Graph::getStationName(int id) {
    if (id < 0 || id >= id2name.size()) return "";
    return id2name[id];
}

// 获取所有站点
std::vector<std::string> Graph::getAllStations() {
    return id2name;
}

// 获取邻接边
std::vector<Edge> Graph::getAdjEdges(int id) {
    if (id < 0 || id >= adj.size()) return {};
    return adj[id];
}

// 获取顶点数
int Graph::getVertexCount() {
    return id2name.size();
}

// 清空图的所有数据
bool Graph::clear() {
    name2id.clear();
    id2name.clear();
    adj.clear();
    return true;
}