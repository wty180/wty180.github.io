#include "subway_manager.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool SubwayManager::addStation(const std::string& name) {
    return graph.addStation(name);
}

bool SubwayManager::removeStation(const std::string& name) {
    return graph.removeStation(name);
}

std::vector<std::string> SubwayManager::getAllStations() {
    return graph.getAllStations();
}

// 内部辅助方法，检查站点是否存在
bool SubwayManager::hasStation(const std::string& name) {
    return graph.getStationId(name) != -1;
}

bool SubwayManager::addLine(const std::string& from, const std::string& to, int distance) {
    return graph.addEdge(from, to, distance);
}

PathResult SubwayManager::searchShortestPath(const std::string& start, const std::string& end) {
    return SubwayAlgorithm::dijkstra(graph, start, end);
}

// 封装接口实现
int SubwayManager::getStationId(const std::string& name) {
    return graph.getStationId(name);
}

std::vector<Edge> SubwayManager::getAdjEdges(int stationId) {
    return graph.getAdjEdges(stationId);
}

std::string SubwayManager::getStationName(int stationId) {
    return graph.getStationName(stationId);
}

// 新增：保存数据到文件
bool SubwayManager::saveToFile(const std::string& filename) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "无法打开文件用于保存: " << filename << std::endl;
        return false;
    }
    
    try {
        // 1. 保存所有站点
        std::vector<std::string> stations = getAllStations();
        size_t stationCount = stations.size();
        outFile.write(reinterpret_cast<const char*>(&stationCount), sizeof(stationCount));
        
        for (const auto& station : stations) {
            // 保存站点名称长度和内容
            size_t nameLength = station.length();
            outFile.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
            outFile.write(station.c_str(), nameLength);
        }
        
        // 2. 保存所有边（线路）
        size_t edgeCount = 0;
        std::vector<std::tuple<std::string, std::string, int>> edges;
        
        for (const auto& fromName : stations) {
            int fromId = getStationId(fromName);
            if (fromId == -1) continue;
            
            std::vector<Edge> adjEdges = getAdjEdges(fromId);
            
            for (const Edge& e : adjEdges) {
                std::string toName = getStationName(e.to);
                // 避免重复保存（只保存 from < to 的边）
                if (fromName < toName) {
                    edges.emplace_back(fromName, toName, e.weight);
                    edgeCount++;
                }
            }
        }
        
        outFile.write(reinterpret_cast<const char*>(&edgeCount), sizeof(edgeCount));
        for (const auto& edge : edges) {
            const auto& [from, to, weight] = edge;
            
            // 保存起点
            size_t fromLength = from.length();
            outFile.write(reinterpret_cast<const char*>(&fromLength), sizeof(fromLength));
            outFile.write(from.c_str(), fromLength);
            
            // 保存终点
            size_t toLength = to.length();
            outFile.write(reinterpret_cast<const char*>(&toLength), sizeof(toLength));
            outFile.write(to.c_str(), toLength);
            
            // 保存距离
            outFile.write(reinterpret_cast<const char*>(&weight), sizeof(weight));
        }
        
        outFile.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "保存文件时发生错误: " << e.what() << std::endl;
        outFile.close();
        return false;
    }
}

// 新增：从文件载入数据
bool SubwayManager::loadFromFile(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "无法打开文件用于载入: " << filename << std::endl;
        return false;
    }
    
    try {
        // 清空当前图数据
        graph.clear();
        
        // 1. 读取所有站点
        size_t stationCount;
        inFile.read(reinterpret_cast<char*>(&stationCount), sizeof(stationCount));
        
        for (size_t i = 0; i < stationCount; ++i) {
            size_t nameLength;
            inFile.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
            
            // 安全检查：避免过长的名称
            if (nameLength > 1000) {
                std::cerr << "站点名称过长，可能文件已损坏" << std::endl;
                inFile.close();
                return false;
            }
            
            std::string stationName(nameLength, '\0');
            inFile.read(&stationName[0], nameLength);
            
            // 添加站点
            if (!addStation(stationName)) {
                std::cerr << "添加站点失败: " << stationName << std::endl;
            }
        }
        
        // 2. 读取所有边
        size_t edgeCount;
        inFile.read(reinterpret_cast<char*>(&edgeCount), sizeof(edgeCount));
        
        for (size_t i = 0; i < edgeCount; ++i) {
            // 读取起点
            size_t fromLength;
            inFile.read(reinterpret_cast<char*>(&fromLength), sizeof(fromLength));
            
            // 安全检查
            if (fromLength > 1000) {
                std::cerr << "起点名称过长，可能文件已损坏" << std::endl;
                inFile.close();
                return false;
            }
            
            std::string from(fromLength, '\0');
            inFile.read(&from[0], fromLength);
            
            // 读取终点
            size_t toLength;
            inFile.read(reinterpret_cast<char*>(&toLength), sizeof(toLength));
            
            // 安全检查
            if (toLength > 1000) {
                std::cerr << "终点名称过长，可能文件已损坏" << std::endl;
                inFile.close();
                return false;
            }
            
            std::string to(toLength, '\0');
            inFile.read(&to[0], toLength);
            
            // 读取距离
            int weight;
            inFile.read(reinterpret_cast<char*>(&weight), sizeof(weight));
            
            // 安全检查：距离应为正数
            if (weight <= 0) {
                std::cerr << "距离应为正数，跳过此边: " << from << " -> " << to << std::endl;
                continue;
            }
            
            // 添加线路
            if (!addLine(from, to, weight)) {
                std::cerr << "添加线路失败: " << from << " -> " << to << " (" << weight << ")" << std::endl;
            }
        }
        
        inFile.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "载入文件时发生错误: " << e.what() << std::endl;
        inFile.close();
        return false;
    }
}