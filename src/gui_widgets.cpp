#include "gui_widgets.h"
#include <QPainter>
#include <QInputDialog>
#include <QMessageBox>
#include <QString>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QFileDialog>
#include <QDir>
#include <QSpacerItem>
#include <iostream>

// 构造函数：初始化界面和控件
SubwayGUI::SubwayGUI(QWidget* parent) : QWidget(parent) {
    // 设置界面布局（画布 + 底部控件栏）
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // 顶部添加一个占位widget，让控件栏在底部
    QWidget* topSpacer = new QWidget();
    topSpacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mainLayout->addWidget(topSpacer);
    
    // 底部控件栏
    QHBoxLayout* ctrlLayout = new QHBoxLayout();
    
    // 1. 添加线路控件
    QLabel* lblFrom = new QLabel("起点：");
    QLineEdit* leFrom = new QLineEdit();
    leFrom->setMaximumWidth(80);
    QLabel* lblTo = new QLabel("终点：");
    QLineEdit* leTo = new QLineEdit();
    leTo->setMaximumWidth(80);
    QLabel* lblDist = new QLabel("距离：");
    QLineEdit* leDist = new QLineEdit();
    leDist->setMaximumWidth(60);
    QPushButton* btnAddEdge = new QPushButton("添加线路");
    btnAddEdge->setMaximumWidth(80);
    
    // 2. 删除站点控件
    QLabel* lblDel = new QLabel("删除站点：");
    QLineEdit* leDel = new QLineEdit();
    leDel->setMaximumWidth(80);
    QPushButton* btnDel = new QPushButton("删除");
    btnDel->setMaximumWidth(60);
    
    // 3. 搜索路径控件
    QLabel* lblStart = new QLabel("路径起点：");
    QLineEdit* leStart = new QLineEdit();
    leStart->setMaximumWidth(80);
    QLabel* lblEnd = new QLabel("路径终点：");
    QLineEdit* leEnd = new QLineEdit();
    leEnd->setMaximumWidth(80);
    QPushButton* btnSearch = new QPushButton("搜索最短路径");
    btnSearch->setMaximumWidth(100);
    
    // 4. 保存/载入控件
    QPushButton* btnSave = new QPushButton("保存");
    btnSave->setMaximumWidth(60);
    QPushButton* btnLoad = new QPushButton("载入");
    btnLoad->setMaximumWidth(60);
    
    // 添加控件到布局
    ctrlLayout->addWidget(lblFrom);
    ctrlLayout->addWidget(leFrom);
    ctrlLayout->addWidget(lblTo);
    ctrlLayout->addWidget(leTo);
    ctrlLayout->addWidget(lblDist);
    ctrlLayout->addWidget(leDist);
    ctrlLayout->addWidget(btnAddEdge);
    ctrlLayout->addSpacing(10);
    
    ctrlLayout->addWidget(lblDel);
    ctrlLayout->addWidget(leDel);
    ctrlLayout->addWidget(btnDel);
    ctrlLayout->addSpacing(10);
    
    ctrlLayout->addWidget(lblStart);
    ctrlLayout->addWidget(leStart);
    ctrlLayout->addWidget(lblEnd);
    ctrlLayout->addWidget(leEnd);
    ctrlLayout->addWidget(btnSearch);
    ctrlLayout->addSpacing(10);
    
    ctrlLayout->addWidget(btnSave);
    ctrlLayout->addWidget(btnLoad);
    ctrlLayout->addStretch(1);  // 添加弹性空间，让控件靠左显示
    
    // 创建一个容器widget来容纳控件栏
    QWidget* ctrlWidget = new QWidget();
    ctrlWidget->setLayout(ctrlLayout);
    ctrlWidget->setStyleSheet("background-color: #f0f0f0; padding: 5px;");
    
    mainLayout->addWidget(ctrlWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    setLayout(mainLayout);
    
    // 绑定信号槽
    connect(btnAddEdge, &QPushButton::clicked, this, [=]() {
        QString from = leFrom->text().trimmed();
        QString to = leTo->text().trimmed();
        bool ok;
        int dist = leDist->text().toInt(&ok);
        if (from.isEmpty() || to.isEmpty() || !ok || dist <= 0) {
            QMessageBox::warning(this, "错误", "请输入有效的起点、终点和正整数距离！");
            return;
        }
        bool success = manager.addLine(from.toStdString(), to.toStdString(), dist);
        if (success) {
            QMessageBox::information(this, "成功", "线路添加成功！");
            update(); // 刷新画布
        } else {
            QMessageBox::warning(this, "错误", "线路添加失败（站点不存在或重复）！");
        }
    });
    
    connect(btnDel, &QPushButton::clicked, this, [=]() {
        QString name = leDel->text().trimmed();
        if (name.isEmpty()) {
            QMessageBox::warning(this, "错误", "请输入要删除的站点名称！");
            return;
        }
        bool success = manager.removeStation(name.toStdString());
        if (success) {
            stationDrawMap.erase(name.toStdString()); // 删除绘制信息
            QMessageBox::information(this, "成功", "站点删除成功！");
            update(); // 刷新画布
        } else {
            QMessageBox::warning(this, "错误", "站点删除失败（站点不存在）！");
        }
    });
    
    connect(btnSearch, &QPushButton::clicked, this, [=]() {
        QString start = leStart->text().trimmed();
        QString end = leEnd->text().trimmed();
        if (start.isEmpty() || end.isEmpty()) {
            QMessageBox::warning(this, "错误", "请输入路径起点和终点！");
            return;
        }
        currentPath = manager.searchShortestPath(start.toStdString(), end.toStdString());
        if (currentPath.isValid) {
            // 显示路径信息
            QString pathStr;
            for (const std::string& s : currentPath.path) {
                pathStr += QString::fromStdString(s) + " → ";
            }
            pathStr.chop(4); // 去掉最后一个" → "
            QString msg = QString("最短路径：%1\n总距离：%2").arg(pathStr).arg(currentPath.totalDistance);
            QMessageBox::information(this, "路径结果", msg);
        } else {
            QMessageBox::warning(this, "错误", "路径不存在（站点不存在或不可达）！");
        }
        update(); // 刷新画布（高亮路径）
    });
    
    // 新增：保存按钮的连接
    connect(btnSave, &QPushButton::clicked, this, &SubwayGUI::saveToFile);
    
    // 新增：载入按钮的连接
    connect(btnLoad, &QPushButton::clicked, this, &SubwayGUI::loadFromFile);
    
    // 初始化当前路径为无效
    currentPath.isValid = false;
    
    // 设置窗口最小尺寸
    setMinimumSize(1000, 700);
}

// 鼠标点击事件：添加站点
void SubwayGUI::mousePressEvent(QMouseEvent* event) {
    // 只处理左键点击
    if (event->button() != Qt::LeftButton) return;
    // 获取点击坐标
    QPoint pos = event->pos();
    // 检查是否点击在已有站点上（避免重复添加）
    for (const auto& pair : stationDrawMap) {
        const DrawStation& ds = pair.second;
        int dx = pos.x() - ds.pos.x();
        int dy = pos.y() - ds.pos.y();
        if (dx*dx + dy*dy <= ds.radius*ds.radius) {
            return; // 点击在已有站点上，不添加
        }
    }
    // 弹出输入框，输入站点名称
    bool ok;
    QString name = QInputDialog::getText(this, "添加站点", "请输入站点名称：", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;
    // 添加站点到业务层
    bool success = manager.addStation(name.toStdString());
    if (success) {
        // 记录绘制信息
        DrawStation ds;
        ds.name = name.toStdString();
        ds.pos = pos;
        stationDrawMap[name.toStdString()] = ds;
        update(); // 刷新画布
    } else {
        QMessageBox::warning(this, "错误", "站点名称重复，添加失败！");
    }
}

// 绘制事件：绘制站点、线路、高亮路径
void SubwayGUI::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing); // 抗锯齿
    // 1. 绘制线路（边）
    drawEdges(painter);
    // 2. 绘制站点（顶点）
    drawStations(painter);
    // 3. 高亮最短路径
    if (currentPath.isValid) {
        highlightPath(painter);
    }
}

// 绘制站点
void SubwayGUI::drawStations(QPainter& painter) {
    for (const auto& pair : stationDrawMap) {
        const DrawStation& ds = pair.second;
        // 绘制站点圆形
        painter.setBrush(Qt::lightGray);
        painter.setPen(Qt::black);
        painter.drawEllipse(ds.pos, ds.radius, ds.radius);
        // 绘制站点名称
        painter.setPen(Qt::black);
        painter.drawText(ds.pos.x() - ds.radius, ds.pos.y() + ds.radius + 15, QString::fromStdString(ds.name));
    }
}

// 绘制线路（边）【修改了直接访问graph的代码，改为调用封装接口】
void SubwayGUI::drawEdges(QPainter& painter) {
    // 获取所有站点
    std::vector<std::string> stations = manager.getAllStations();
    painter.setPen(QPen(Qt::blue, 2)); // 线路颜色：蓝色，宽度2
    for (const std::string& fromName : stations) {
        // 替换manager.graph.getStationId为manager.getStationId
        int fromId = manager.getStationId(fromName);
        if (fromId == -1) continue;
        // 替换manager.graph.getAdjEdges为manager.getAdjEdges
        std::vector<Edge> edges = manager.getAdjEdges(fromId);
        for (const Edge& e : edges) {
            // 替换manager.graph.getStationName为manager.getStationName
            std::string toName = manager.getStationName(e.to);
            // 避免重复绘制（只绘制from < to的边）
            if (fromName > toName) continue;
            // 获取两个站点的绘制坐标
            auto itFrom = stationDrawMap.find(fromName);
            auto itTo = stationDrawMap.find(toName);
            if (itFrom == stationDrawMap.end() || itTo == stationDrawMap.end()) continue;
            QPoint fromPos = itFrom->second.pos;
            QPoint toPos = itTo->second.pos;
            // 绘制线路
            painter.drawLine(fromPos, toPos);
            // 绘制距离（在线路中点）
            QPoint midPos = (fromPos + toPos) / 2;
            painter.drawText(midPos, QString::number(e.weight));
        }
    }
}

// 高亮最短路径
void SubwayGUI::highlightPath(QPainter& painter) {
    if (currentPath.path.size() < 2) return;
    // 设置高亮样式：红色，宽度4
    painter.setPen(QPen(Qt::red, 4));
    // 遍历路径中的相邻站点，绘制高亮线路
    for (int i = 0; i < currentPath.path.size() - 1; ++i) {
        const std::string& fromName = currentPath.path[i];
        const std::string& toName = currentPath.path[i+1];
        auto itFrom = stationDrawMap.find(fromName);
        auto itTo = stationDrawMap.find(toName);
        if (itFrom == stationDrawMap.end() || itTo == stationDrawMap.end()) continue;
        QPoint fromPos = itFrom->second.pos;
        QPoint toPos = itTo->second.pos;
        painter.drawLine(fromPos, toPos);
        // 高亮站点（填充红色）
        painter.setBrush(Qt::red);
        painter.drawEllipse(itFrom->second.pos, itFrom->second.radius, itFrom->second.radius);
        painter.drawEllipse(itTo->second.pos, itTo->second.radius, itTo->second.radius);
        painter.setBrush(Qt::lightGray); // 恢复默认画笔
    }
}

// 槽函数：删除站点（备用，与UI绑定的lambda已实现，此处留扩展）
void SubwayGUI::onRemoveStation(const QString& name) {
    bool success = manager.removeStation(name.toStdString());
    if (success) {
        stationDrawMap.erase(name.toStdString());
        update();
    }
}

// 槽函数：搜索路径（备用）
void SubwayGUI::onSearchPath(const QString& start, const QString& end) {
    currentPath = manager.searchShortestPath(start.toStdString(), end.toStdString());
    update();
}

// 槽函数：添加线路（备用）
void SubwayGUI::onAddEdge(const QString& from, const QString& to, int distance) {
    manager.addLine(from.toStdString(), to.toStdString(), distance);
    update();
}

// 保存数据到文件（支持自定义文件名）
void SubwayGUI::saveToFile() {
    // 弹出文件保存对话框，让用户选择保存位置和文件名
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "保存地铁数据",
        QDir::currentPath(),
        "地铁数据文件 (*.dat);;所有文件 (*.*)"
    );
    
    if (fileName.isEmpty()) {
        return; // 用户取消了保存
    }
    
    // 确保文件以 .dat 结尾
    if (!fileName.endsWith(".dat")) {
        fileName += ".dat";
    }
    
    // 保存图数据
    bool graphSaved = manager.saveToFile(fileName.toStdString());
    
    // 保存绘制信息到另一个文件
    std::string drawInfoFile = fileName.toStdString() + ".draw";
    std::ofstream drawFile(drawInfoFile, std::ios::binary);
    if (drawFile.is_open()) {
        size_t stationCount = stationDrawMap.size();
        drawFile.write(reinterpret_cast<const char*>(&stationCount), sizeof(stationCount));
        
        for (const auto& pair : stationDrawMap) {
            const DrawStation& ds = pair.second;
            
            // 保存站点名称
            size_t nameLength = ds.name.length();
            drawFile.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
            drawFile.write(ds.name.c_str(), nameLength);
            
            // 保存位置信息
            drawFile.write(reinterpret_cast<const char*>(&ds.pos), sizeof(ds.pos));
            
            // 保存半径
            drawFile.write(reinterpret_cast<const char*>(&ds.radius), sizeof(ds.radius));
        }
        
        drawFile.close();
    }
    
    if (graphSaved) {
        QMessageBox::information(this, "成功", QString("地铁数据保存成功！\n文件: %1").arg(fileName));
    } else {
        QMessageBox::warning(this, "错误", "地铁数据保存失败！");
    }
}

// 从文件载入数据（支持选择文件）
void SubwayGUI::loadFromFile() {
    // 弹出文件打开对话框，让用户选择要载入的文件
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "载入地铁数据",
        QDir::currentPath(),
        "地铁数据文件 (*.dat);;所有文件 (*.*)"
    );
    
    if (fileName.isEmpty()) {
        return; // 用户取消了载入
    }
    
    // 载入图数据
    bool graphLoaded = manager.loadFromFile(fileName.toStdString());
    
    if (!graphLoaded) {
        QMessageBox::warning(this, "错误", QString("地铁数据载入失败！\n文件: %1").arg(fileName));
        return;
    }
    
    // 尝试载入绘制信息
    std::string drawInfoFile = fileName.toStdString() + ".draw";
    std::ifstream drawFile(drawInfoFile, std::ios::binary);
    stationDrawMap.clear();
    
    if (drawFile.is_open()) {
        size_t stationCount;
        drawFile.read(reinterpret_cast<char*>(&stationCount), sizeof(stationCount));
        
        for (size_t i = 0; i < stationCount; ++i) {
            // 读取站点名称
            size_t nameLength;
            drawFile.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
            std::string name(nameLength, '\0');
            drawFile.read(&name[0], nameLength);
            
            // 读取位置信息
            DrawStation ds;
            ds.name = name;
            drawFile.read(reinterpret_cast<char*>(&ds.pos), sizeof(ds.pos));
            
            // 读取半径
            drawFile.read(reinterpret_cast<char*>(&ds.radius), sizeof(ds.radius));
            
            stationDrawMap[name] = ds;
        }
        
        drawFile.close();
    } else {
        // 如果没有保存的绘制信息，生成默认位置
        generateDefaultPositions();
    }
    
    // 清空当前路径
    currentPath.isValid = false;
    
    // 刷新界面
    update();
    
    QMessageBox::information(this, "成功", QString("地铁数据载入成功！\n文件: %1").arg(fileName));
}

// 为载入的站点生成默认位置
void SubwayGUI::generateDefaultPositions() {
    stationDrawMap.clear();
    
    std::vector<std::string> stations = manager.getAllStations();
    int x = 100;  // 起始x坐标
    int y = 100;  // 起始y坐标
    int spacing = 80;  // 间距
    
    for (size_t i = 0; i < stations.size(); ++i) {
        const std::string& name = stations[i];
        
        // 每行显示5个站点，然后换行
        if (i > 0 && i % 5 == 0) {
            x = 100;
            y += spacing;
        }
        
        DrawStation ds;
        ds.name = name;
        ds.pos = QPoint(x, y);
        ds.radius = 10;
        
        stationDrawMap[name] = ds;
        
        x += spacing;
    }
}