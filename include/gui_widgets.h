#ifndef GUI_WIDGETS_H
#define GUI_WIDGETS_H

#include <QWidget>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <unordered_map>
#include <string>
#include <fstream>
#include "subway_manager.h"

// 站点绘制信息
struct DrawStation {
    std::string name;
    QPoint pos;
    int radius = 10;  // 站点绘制半径
};

// 地铁GUI界面类
class SubwayGUI : public QWidget {
    Q_OBJECT

private:
    SubwayManager manager;  // 业务逻辑管理器
    std::unordered_map<std::string, DrawStation> stationDrawMap;  // 站点绘制信息
    PathResult currentPath;  // 当前搜索结果路径

public:
    explicit SubwayGUI(QWidget* parent = nullptr);
    
    // 鼠标事件：添加站点
    void mousePressEvent(QMouseEvent* event) override;
    
    // 绘制事件
    void paintEvent(QPaintEvent* event) override;

private slots:
    void onRemoveStation(const QString& name);
    void onSearchPath(const QString& start, const QString& end);
    void onAddEdge(const QString& from, const QString& to, int distance);

private:
    void drawStations(QPainter& painter);
    void drawEdges(QPainter& painter);
    void highlightPath(QPainter& painter);
    
    // 修改后的保存和载入方法（无参数）
    void saveToFile();
    void loadFromFile();
    
    // 辅助方法：为载入的站点生成默认位置
    void generateDefaultPositions();
};

#endif // GUI_WIDGETS_H