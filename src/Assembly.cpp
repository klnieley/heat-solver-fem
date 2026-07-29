// src/Assembly.cpp
#include "Assembly.h"
#include "Element.h"
#include <iostream> // 用于报错提示

void assembleGlobalMatrix(
    const Mesh& mesh,
    double kappa,
    double Q,
    Eigen::MatrixXd& K,
    Eigen::VectorXd& F)
{
    int nNodes = mesh.getNumNodes(); // 应该是 9

    // 1. 重置矩阵和向量大小为 9x9 和 9x1，全部清零
    K = Eigen::MatrixXd::Zero(nNodes, nNodes);
    F = Eigen::VectorXd::Zero(nNodes);

    // 2. 遍历所有单元 (共 4 个)
    const auto& elements = mesh.getElements();
    const auto& nodes = mesh.getNodes();

    for (const auto& elem : elements) {
        // 2.1 获取当前单元 4 个节点的全局编号
        int n0 = elem.nodeIds[0];
        int n1 = elem.nodeIds[1];
        int n2 = elem.nodeIds[2];
        int n3 = elem.nodeIds[3];

        // 2.2 准备这 4 个节点的物理坐标 (用于计算单元矩阵)
        std::vector<Eigen::Vector2d> coords(4);
        coords[0] = Eigen::Vector2d(nodes[n0].x, nodes[n0].y);
        coords[1] = Eigen::Vector2d(nodes[n1].x, nodes[n1].y);
        coords[2] = Eigen::Vector2d(nodes[n2].x, nodes[n2].y);
        coords[3] = Eigen::Vector2d(nodes[n3].x, nodes[n3].y);

        // 2.3 调用 Day 2 写的函数，算出该单元的 4x4 刚度矩阵 Ke
        Eigen::Matrix4d Ke = computeElementStiffness(kappa, coords);

        // 2.4 【关键】组装：将 Ke 累加到全局 K 的对应位置
        // 局部节点 (0,1,2,3) 对应全局节点 (n0, n1, n2, n3)
        // 使用局部索引 a 和 b 遍历 4x4
        for (int a = 0; a < 4; ++a) {
            int globalRow = elem.nodeIds[a]; // 全局行号
            for (int b = 0; b < 4; ++b) {
                int globalCol = elem.nodeIds[b]; // 全局列号
                K(globalRow, globalCol) += Ke(a, b);
            }
        }

        // 2.5 【暂不处理】载荷向量 F（热源 Q）我们明天加，今天先设为 0
        // 即 F 暂时全是 0
    }
}