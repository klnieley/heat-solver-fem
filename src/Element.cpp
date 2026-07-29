// src/Element.cpp
#include "Element.h"
#include <cmath>

Eigen::Matrix4d computeElementStiffness(
    double kappa,
    const std::vector<Eigen::Vector2d>& nodeCoords)
{
    // 1. 预定义 2x2 高斯积分点 (xi, eta) 和 权重 w
    // 积分点坐标: ±1/sqrt(3) ≈ 0.5773502691896257
    const double sqrt3_inv = 0.5773502691896257;
    const double gaussPts[2] = { -sqrt3_inv, sqrt3_inv };
    const double gaussWeights[2] = { 1.0, 1.0 }; // 权重都是1

    // 初始化 4x4 刚度矩阵，全设为 0
    Eigen::Matrix4d Ke = Eigen::Matrix4d::Zero();

    // 2. 双重循环，遍历 4 个高斯点 (xi, eta)
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            double xi = gaussPts[i];
            double eta = gaussPts[j];
            double w = gaussWeights[i] * gaussWeights[j]; // 面积权重 = 1*1

            // ---- (1) 计算 4 个形函数对 (xi, eta) 的偏导数 ----
            // 注意顺序: node 0(左下), 1(右下), 2(右上), 3(左上)
            double dN_dxi[4];
            double dN_deta[4];

            dN_dxi[0] = -0.25 * (1 - eta);
            dN_dxi[1] = 0.25 * (1 - eta);
            dN_dxi[2] = 0.25 * (1 + eta);
            dN_dxi[3] = -0.25 * (1 + eta);

            dN_deta[0] = -0.25 * (1 - xi);
            dN_deta[1] = -0.25 * (1 + xi);
            dN_deta[2] = 0.25 * (1 + xi);
            dN_deta[3] = 0.25 * (1 - xi);

            // ---- (2) 构建 雅可比矩阵 J (2x2) ----
            // J = [ dx/dxi,  dy/dxi ]
            //     [ dx/deta, dy/deta ]
            double J00 = 0, J01 = 0;
            double J10 = 0, J11 = 0;
            for (int n = 0; n < 4; ++n) {
                J00 += dN_dxi[n] * nodeCoords[n].x();
                J01 += dN_dxi[n] * nodeCoords[n].y();
                J10 += dN_deta[n] * nodeCoords[n].x();
                J11 += dN_deta[n] * nodeCoords[n].y();
            }

            // 计算雅可比行列式 detJ
            double detJ = J00 * J11 - J01 * J10;
            if (detJ <= 0) {
                // 如果行列式为负或零，说明节点编号顺序错了（不是逆时针）
                throw std::runtime_error("Element Jacobian determinant <= 0! Check node order.");
            }

            // 计算雅可比矩阵的逆矩阵
            // invJ = [ J11/detJ,  -J01/detJ ]
            //        [ -J10/detJ,  J00/detJ ]
            double invJ00 = J11 / detJ;
            double invJ01 = -J01 / detJ;
            double invJ10 = -J10 / detJ;
            double invJ11 = J00 / detJ;

            // ---- (3) 构建 B 矩阵 (2x4) ----
            // B = [ dN0/dx, dN1/dx, dN2/dx, dN3/dx ]
            //     [ dN0/dy, dN1/dy, dN2/dy, dN3/dy ]
            // 利用链式法则: dN/dx = invJ * dN/dxi
            Eigen::Matrix<double, 2, 4> B;
            for (int n = 0; n < 4; ++n) {
                double dN_dx = invJ00 * dN_dxi[n] + invJ01 * dN_deta[n];
                double dN_dy = invJ10 * dN_dxi[n] + invJ11 * dN_deta[n];
                B(0, n) = dN_dx;
                B(1, n) = dN_dy;
            }

            // ---- (4) 计算 K 的贡献并累加 ----
            // Ke += B^T * kappa * B * detJ * w
            // 注意: B^T (4x2) * B (2x4) 得到 4x4
            Ke += B.transpose() * kappa * B * detJ * w;
        }
    }

    return Ke;
}