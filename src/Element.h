// src/Element.h
#pragma once

#include <Eigen/Core>
#include <vector>

// 计算单个四边形单元的刚度矩阵
// kappa: 导热系数 (标量)
// nodeCoords: 4个节点的物理坐标，按逆时针顺序 [左下, 右下, 右上, 左上]
// 返回: 4x4 的单元刚度矩阵
Eigen::Matrix4d computeElementStiffness(
    double kappa,
    const std::vector<Eigen::Vector2d>& nodeCoords
);