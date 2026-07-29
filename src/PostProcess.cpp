// src/PostProcess.cpp
#include "PostProcess.h"
#include <fstream>
#include <iostream>

void writeVTK(const std::string& filename, const Mesh& mesh, const Eigen::VectorXd& temperature) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open " << filename << std::endl;
        return;
    }

    const auto& nodes = mesh.getNodes();
    const auto& elements = mesh.getElements();

    // 1. 写 VTK 文件头
    file << "# vtk DataFile Version 3.0\n";
    file << "Heat Conduction Result\n";
    file << "ASCII\n";
    file << "DATASET UNSTRUCTURED_GRID\n";

    // 2. 写节点坐标 (POINTS)
    file << "POINTS " << nodes.size() << " double\n";
    for (const auto& n : nodes) {
        file << n.x << " " << n.y << " 0.0\n";  // 2D 问题，Z 设为 0
    }

    // 3. 写单元连接 (CELLS)
    // 格式: 总单元数, 总数据长度 (每个单元 1(数量) + 4(节点) = 5 个 int)
    int numElems = elements.size();
    file << "CELLS " << numElems << " " << numElems * 5 << "\n";
    for (const auto& e : elements) {
        file << "4 " << e.nodeIds[0] << " " << e.nodeIds[1] << " "
            << e.nodeIds[2] << " " << e.nodeIds[3] << "\n";
    }

    // 4. 写单元类型 (CELL_TYPES)
    // 9 代表 VTK_QUAD (四边形)
    file << "CELL_TYPES " << numElems << "\n";
    for (int i = 0; i < numElems; ++i) {
        file << "9\n";
    }

    // 5. 写节点数据 (POINT_DATA) - 就是温度值
    file << "POINT_DATA " << nodes.size() << "\n";
    file << "SCALARS temperature double 1\n";
    file << "LOOKUP_TABLE default\n";
    for (int i = 0; i < temperature.size(); ++i) {
        file << temperature(i) << "\n";
    }

    file.close();
    std::cout << "VTK file saved to: " << filename << std::endl;
}