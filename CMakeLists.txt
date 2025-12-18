# 最小CMake版本要求（Qt 5/6兼容）
cmake_minimum_required(VERSION 3.5)

# 项目名称+语言（C++）
project(subway_path LANGUAGES CXX)

# 设置C++标准（C++17，兼容现代Qt特性）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 启用Qt的自动MOC（处理Q_OBJECT宏）、UIC、RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 设置Qt模块路径（可选，适配不同系统Qt安装路径）
# 如果Qt未加入系统环境变量，需手动指定：
# set(CMAKE_PREFIX_PATH "你的Qt安装路径/lib/cmake")

# 查找Qt核心模块（Core、Gui、Widgets）
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
# 兼容Qt5（注释上方，取消下方注释）
# find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

# 收集源文件和头文件（匹配之前的目录结构）
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)

# 头文件列表
set(HEADERS
    ${INCLUDE_DIR}/graph.h
    ${INCLUDE_DIR}/subway_algorithm.h
    ${INCLUDE_DIR}/subway_manager.h
    ${INCLUDE_DIR}/gui_widgets.h
)

# 源文件列表
set(SOURCES
    ${SRC_DIR}/graph.cpp
    ${SRC_DIR}/subway_algorithm.cpp
    ${SRC_DIR}/subway_manager.cpp
    ${SRC_DIR}/gui_widgets.cpp
    ${SRC_DIR}/main.cpp
)

# 添加可执行文件
add_executable(${PROJECT_NAME}
    ${HEADERS}
    ${SOURCES}
)

# 链接Qt库
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    # Qt5兼容：替换为
    # Qt5::Core
    # Qt5::Gui
    # Qt5::Widgets
)

# 包含头文件目录（让编译器找到include下的头文件）
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})

# 可选：设置输出目录（编译后的可执行文件放在bin目录）
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/bin)

# Windows下：自动复制Qt运行库到输出目录（可选，方便运行）
if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE_DIR:Qt6::Core>/Qt6Core.dll
        $<TARGET_FILE_DIR:Qt6::Gui>/Qt6Gui.dll
        $<TARGET_FILE_DIR:Qt6::Widgets>/Qt6Widgets.dll
        $<TARGET_FILE_DIR:Qt6::Core>/libgcc_s_seh-1.dll
        $<TARGET_FILE_DIR:Qt6::Core>/libstdc++-6.dll
        $<TARGET_FILE_DIR:Qt6::Core>/libwinpthread-1.dll
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
    # Qt5兼容：替换为Qt5::Core/Qt5Gui.dll/Qt5Widgets.dll
endif()