// src/Mesh.h
#pragma once  // 防止重复编译

#include <vector>
#include <Eigen/Core>  // 引用刚才下载的 Eigen 库

// 1. 定义节点结构体
struct Node {
    int id;           // 节点编号
    double x, y;      // 坐标
    bool isFixed;     // 是否为固定温度边界（默认false）
    double fixedTemp; // 固定温度值（默认0）
};

// 2. 定义四边形单元结构体
struct QuadElement {
    int id;               // 单元编号
    int nodeIds[4];       // 四个节点的编号 (逆时针顺序)
};

// 3. 定义网格类
class Mesh {
public:
    // 成员函数：生成矩形网格
    // xmin, xmax: X轴范围  |  ymin, ymax: Y轴范围  |  nx, ny: X和Y方向的单元数量
    void buildRectangularMesh(double xmin, double xmax, double ymin, double ymax, int nx, int ny);

    // 获取节点列表和单元列表（加了 const，保证只读）
    const std::vector<Node>& getNodes() const { return nodes; }
    const std::vector<QuadElement>& getElements() const { return elements; }

    // 获取节点总数和单元总数
    int getNumNodes() const { return (int)nodes.size(); }
    int getNumElements() const { return (int)elements.size(); }

    // 设置某个节点的固定温度和边界状态
    void setFixedTemperature(int nodeId, double temp) {
        if (nodeId >= 0 && nodeId < (int)nodes.size()) {
            nodes[nodeId].isFixed = true;
            nodes[nodeId].fixedTemp = temp;
        }
    }

private:
    std::vector<Node> nodes;          // 存放所有节点
    std::vector<QuadElement> elements; // 存放所有单元
};