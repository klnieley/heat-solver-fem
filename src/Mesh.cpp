// src/Mesh.cpp
#include "Mesh.h"
#include <iostream>  // 用于后续可能的报错，但这里不强制

void Mesh::buildRectangularMesh(double xmin, double xmax, double ymin, double ymax, int nx, int ny) {
    // 清空旧数据（防止重复调用）
    nodes.clear();
    elements.clear();

    // --- 第1步：生成所有节点 ---
    // 总共 (nx + 1) * (ny + 1) 个节点
    double dx = (xmax - xmin) / nx; // X方向步长
    double dy = (ymax - ymin) / ny; // Y方向步长

    int nodeId = 0;
    // 循环：注意这里必须是 <= nx 和 <= ny，因为节点数比单元数多1
    for (int j = 0; j <= ny; ++j) {       // j 代表 Y 方向索引
        for (int i = 0; i <= nx; ++i) {   // i 代表 X 方向索引
            Node n;
            n.id = nodeId;
            n.x = xmin + i * dx;
            n.y = ymin + j * dy;
            n.isFixed = false;   // 默认非边界，后面在主程序里手动设边界
            n.fixedTemp = 0.0;
            nodes.push_back(n);
            nodeId++;
        }
    }

    // --- 第2步：生成所有四边形单元 ---
    int elemId = 0;
    for (int j = 0; j < ny; ++j) {       // j 代表 Y 方向单元索引
        for (int i = 0; i < nx; ++i) {   // i 代表 X 方向单元索引
            QuadElement elem;
            elem.id = elemId;

            // 关键公式：当前网格左下角节点的全局编号
            // 第 j 行第 i 列的节点编号 = j * (nx + 1) + i
            int bottomLeft = j * (nx + 1) + i;
            int bottomRight = bottomLeft + 1;
            int topLeft = (j + 1) * (nx + 1) + i;
            int topRight = topLeft + 1;

            // 逆时针顺序存储 (左下 -> 右下 -> 右上 -> 左上)
            elem.nodeIds[0] = bottomLeft;
            elem.nodeIds[1] = bottomRight;
            elem.nodeIds[2] = topRight;
            elem.nodeIds[3] = topLeft;

            elements.push_back(elem);
            elemId++;
        }
    }
}