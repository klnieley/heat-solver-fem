// src/Assembly.h
#pragma once

#include <Eigen/Dense>
#include "Mesh.h"

// 组装全局刚度矩阵 K (9x9) 和 载荷向量 F (9x1)
// kappa: 导热系数, Q: 热源强度
void assembleGlobalMatrix(
    const Mesh& mesh,
    double kappa,
    double Q,
    Eigen::MatrixXd& K,        // 输出的全局矩阵 (引用)
    Eigen::VectorXd& F         // 输出的全局向量 (引用)
);