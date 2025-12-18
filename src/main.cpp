#include <QApplication>
#include "gui_widgets.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    SubwayGUI w;
    w.setWindowTitle("地铁最短路径搜索系统");
    w.resize(1000, 700); // 增大界面尺寸，方便操作
    w.show();
    return a.exec();
}