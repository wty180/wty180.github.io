#ifndef SUBWAY_MANAGER_H
#define SUBWAY_MANAGER_H

#include "graph.h"
#include "subway_algorithm.h"
#include <string>
#include <vector>
#include <fstream>

// 业务管理类：整合图和算法，提供高层接口
class SubwayManager {
private:
    Graph graph; // 底层图对象

public:
    // 站点管理
    bool addStation(const std::string& name);
    bool removeStation(const std::string& name);
    std::vector<std::string> getAllStations();
    bool hasStation(const std::string& name);
    
    // 线路管理（添加站点间连接）
    bool addLine(const std::string& from, const std::string& to, int distance);
    
    // 路径搜索
    PathResult searchShortestPath(const std::string& start, const std::string& end);
    
    // 封装接口供GUI使用
    int getStationId(const std::string& name);
    std::vector<Edge> getAdjEdges(int stationId);
    std::string getStationName(int stationId);
    
    // 新增：保存和载入方法
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
};

#endif // SUBWAY_MANAGER_H