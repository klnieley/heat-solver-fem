// tests/test_assembly.cpp
#include <gtest/gtest.h>
#include <Eigen/Dense>
#include "Element.h"   // 测试单元刚度矩阵

// 测试用例1：验证单元刚度矩阵的对称性
TEST(ElementStiffnessTest, Symmetry) {
    std::vector<Eigen::Vector2d> coords(4);
    coords[0] = Eigen::Vector2d(0.0, 0.0);
    coords[1] = Eigen::Vector2d(1.0, 0.0);
    coords[2] = Eigen::Vector2d(1.0, 1.0);
    coords[3] = Eigen::Vector2d(0.0, 1.0);

    Eigen::Matrix4d Ke = computeElementStiffness(1.0, coords);

    // 检查对称性
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            EXPECT_NEAR(Ke(i, j), Ke(j, i), 1e-12);
        }
    }
}

// 测试用例2：验证行求和是否为0
TEST(ElementStiffnessTest, RowSumIsZero) {
    std::vector<Eigen::Vector2d> coords(4);
    coords[0] = Eigen::Vector2d(0.0, 0.0);
    coords[1] = Eigen::Vector2d(1.0, 0.0);
    coords[2] = Eigen::Vector2d(1.0, 1.0);
    coords[3] = Eigen::Vector2d(0.0, 1.0);

    Eigen::Matrix4d Ke = computeElementStiffness(1.0, coords);

    for (int i = 0; i < 4; ++i) {
        double rowSum = Ke.row(i).sum();
        EXPECT_NEAR(rowSum, 0.0, 1e-12);
    }
}