cmake_minimum_required(VERSION 3.10)
project(HeatSolver)

# 指定 C++ 标准（要用到 C++11 的特性）
set(CMAKE_CXX_STANDARD 11)

# 添加可执行文件
add_executable(HeatSolver 
    src/main.cpp 
    src/Mesh.cpp  # 注意：Mesh.h 不需要加进来，因为 main.cpp 里已经包含了
    src/Element.cpp
    src/Assembly.cpp
    src/PostProcess.cpp
 "src/Element.cpp" "src/Element.h" "src/Assembly.h" "src/Assembly.cpp" "src/PostProcess.cpp" "src/PostProcess.h")

# 关键步骤：告诉编译器去哪里找 Eigen 头文件
# 因为我们下载的 Eigen 文件夹在 external/eigen 里
target_include_directories(HeatSolver PRIVATE 
    ${CMAKE_SOURCE_DIR}/external
)