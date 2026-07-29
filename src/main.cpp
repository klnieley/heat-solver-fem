// src/main.cpp
#include <iostream>
#include "Mesh.h"
#include "Assembly.h"
#include "PostProcess.h"
//#include <Eigen/SparseCholesky>
//#include <Eigen/Cholesky>
//#include <Eigen/LU>   // 使用 LU 分解
#include <Eigen/QR>   // 使用 ColPivHouseholderQR

int main() {
    // 1. 生成 2x2 网格 (9个节点)
    Mesh mesh;
    mesh.buildRectangularMesh(0.0, 1.0, 0.0, 1.0, 4, 4);

    // 2. 【新增】手动设置边界条件 (固定温度)
    // 获取节点列表的引用 (注意: mesh.getNodes() 返回 const，但我们有 Nodes 数组，需要强制修改)
    // 因为 buildRectangularMesh 里把 isFixed 默认设为了 false，我们在这里改为 true
    // 注意：Mesh 类需要提供一个非 const 的获取节点方法，或者我们直接修改 Mesh.h 暴露数据。
    // 简单起见，我们在 main 里直接修改 mesh 的私有成员？不行。
    // 解决方案：在 Mesh.h 里加一个 public 方法：Node& getNode(int id)
    // 或者我们直接在 main 里通过 mesh.getNodes() 获取拷贝再修改？不行，需要改原数据。

    // 鉴于我们之前写的 Mesh.h 中 getNodes() 返回 const，为了今天能快速跑通，
    // 我们直接在 main 里重新定义边界条件，用“已知节点编号”硬编码。
    // 实际上，我们需要修改 Mesh.h 增加一个 setFixedTemperature 方法。
    // 但为了不破坏昨天的代码，我们今天在 main.cpp 里直接操作节点数据。
    // 注意：这需要把 Mesh 的 nodes 改为 public，或者加 setter。
    // 让我们快速更新一下 Mesh.h（见下面的“重要修改”）。

    // 我们假设已经通过下面的“重要修改”让 mesh.setFixedTemperature(0, 0.0) 可用了。
    // 先写逻辑：

    // 固定左下角节点 0 为 0 度
    // 固定右上角节点 8 为 100 度
    // （具体实现取决于你如何修改 Mesh.h）

    // 我们稍后统一处理这个细节，先写组装逻辑
    mesh.setFixedTemperature(0, 0.0);   // 左下角节点 0 固定为 0°C
    mesh.setFixedTemperature(24, 100.0); // 右上角节点 8 固定为 100°C

    // 3. 组装矩阵
    double kappa = 1.0;
    double Q = 0.0; // 今日无热源
    Eigen::MatrixXd K;
    Eigen::VectorXd F;
    assembleGlobalMatrix(mesh, kappa, Q, K, F);

    // 4. 施加 Dirichlet 边界条件 (修改矩阵行)
    //// 节点 0: T = 0
    //int bcNode1 = 0;
    //double bcVal1 = 0.0;
    //// 节点 8: T = 100
    //int bcNode2 = 8;
    //double bcVal2 = 100.0;

    //// 辅助函数：将矩阵的第 row 行置为 0，除了 (row,row) 设为 1，F(row) = value
    //auto applyBC = [&](int row, double value) {
    //    K.row(row).setZero();      // 整行清零
    //    K.col(row).setZero();      // 整列清零 (保证对称性)
    //    K(row, row) = 1.0;         // 对角设为 1
    //    F(row) = value;            // 右端项设为固定温度
    //    };




    // 在 applyBC 之前，先把边界节点的影响从载荷中减掉
    int bcNode1 = 0;
    double bcVal1 = 0.0;
    int bcNode2 = 8;
    double bcVal2 = 100.0;

    // 对于每个非边界节点 i，从 F(i) 中减去 K(i, bcNode) * bcVal
    for (int i = 0; i < K.rows(); ++i) {
        if (i != bcNode1 && i != bcNode2) {
            F(i) -= K(i, bcNode1) * bcVal1;   // 节点 0 的贡献（0°C，所以不变）
            F(i) -= K(i, bcNode2) * bcVal2;   // 节点 8 的贡献（100°C）
        }
    }

    // 然后再施加边界条件（修改矩阵行和列）
    auto applyBC = [&](int row, double value) {
        K.row(row).setZero();
        K.col(row).setZero();
        K(row, row) = 1.0;
        F(row) = value;
        };

    applyBC(bcNode1, bcVal1);
    applyBC(bcNode2, bcVal2);

    //applyBC(bcNode1, bcVal1);
    //applyBC(bcNode2, bcVal2);

    // 5. 打印结果
    std::cout << "=== Global Stiffness Matrix K (9x9) with BC applied ===" << std::endl;
    std::cout << K << std::endl;

    std::cout << "\n=== Load Vector F (9x1) ===" << std::endl;
    std::cout << F.transpose() << std::endl;


    //// 求解
    //Eigen::SimplicialLLT<Eigen::MatrixXd> solver;
    //solver.compute(K);
    //Eigen::VectorXd T = solver.solve(F);

    //std::cout << "\n=== Temperature at each node ===" << std::endl;
    //for (int i = 0; i < T.size(); ++i) {
    //    std::cout << "Node " << i << ": " << T(i) << " °C" << std::endl;
    //}


    //// 5. 使用 SimplicialLLT 求解线性方程组 K * T = F
    //Eigen::SimplicialLLT<Eigen::MatrixXd> solver;
    //solver.compute(K);

    //if (solver.info() != Eigen::Success) {
    //    std::cerr << "Matrix decomposition failed!" << std::endl;
    //    return -1;
    //}

    //Eigen::VectorXd T = solver.solve(F);

    //// 6. 打印结果
    //std::cout << "\n=== Solution: Temperature at each node ===" << std::endl;
    //for (int i = 0; i < T.size(); ++i) {
    //    std::cout << "Node " << i << ": " << T(i) << " °C" << std::endl;
    //}




    //// 求解 K * T = F
    //Eigen::LLT<Eigen::MatrixXd> solver;
    //solver.compute(K);

    //if (solver.info() != Eigen::Success) {
    //    std::cerr << "Matrix decomposition failed!" << std::endl;
    //    return -1;
    //}

    //Eigen::VectorXd T = solver.solve(F);

    //// 打印温度结果
    //std::cout << "\n=== Temperature at each node ===" << std::endl;
    //for (int i = 0; i < T.size(); ++i) {
    //    std::cout << "Node " << i << ": " << T(i) << " °C" << std::endl;
    //}



// ... 组装和边界条件代码不变 ...

    //// 5. 求解
    //Eigen::PartialPivLU<Eigen::MatrixXd> solver;
    //solver.compute(K);

    //if (solver.info() != Eigen::Success) {
    //    std::cerr << "Matrix decomposition failed!" << std::endl;
    //    return -1;
    //}

    //if (solver.rank() < K.rows()) {
    //    std::cerr << "Matrix is singular! Rank: " << solver.rank()
    //        << " / " << K.rows() << std::endl;
    //    return -1;
    //}

    //Eigen::VectorXd T = solver.solve(F);

    //if (solver.info() != Eigen::Success) {
    //    std::cerr << "Solving failed!" << std::endl;
    //    return -1;
    //}

    //// 6. 打印温度结果
    //std::cout << "\n=== Temperature at each node ===" << std::endl;
    //for (int i = 0; i < T.size(); ++i) {
    //    std::cout << "Node " << i << ": " << T(i) << " °C" << std::endl;
    //}


    //// 使用 FullPivLU 求解（带完整秩检查和条件数）
    //Eigen::FullPivLU<Eigen::MatrixXd> solver;
    //solver.compute(K);

    //if (solver.info() != Eigen::Success) {
    //    std::cerr << "Matrix decomposition failed!" << std::endl;
    //    return -1;
    //}

    //// 打印矩阵的秩和条件数（诊断用）
    //std::cout << "\n=== Matrix Rank: " << solver.rank()
    //    << " / " << K.rows() << std::endl;
    //std::cout << "Condition number: " << solver.condition() << std::endl;

    //// 如果秩不足，直接退出
    //if (solver.rank() < K.rows()) {
    //    std::cerr << "Matrix is singular! Cannot solve uniquely." << std::endl;
    //    return -1;
    //}

    //// 求解
    //Eigen::VectorXd T = solver.solve(F);

    //// 检查求解是否成功
    //if (solver.info() != Eigen::Success) {
    //    std::cerr << "Solving failed!" << std::endl;
    //    return -1;
    //}

    //// 打印结果
    //std::cout << "\n=== Temperature at each node ===" << std::endl;
    //for (int i = 0; i < T.size(); ++i) {
    //    std::cout << "Node " << i << ": " << T(i) << " °C" << std::endl;
    //}





// ... 组装和边界条件之后 ...

// 使用 ColPivHouseholderQR 求解
Eigen::ColPivHouseholderQR<Eigen::MatrixXd> solver;
solver.compute(K);

if (solver.info() != Eigen::Success) {
    std::cerr << "Matrix decomposition failed!" << std::endl;
    return -1;
}

// 打印矩阵的秩（诊断用）
std::cout << "\n=== Matrix Rank: " << solver.rank()
<< " / " << K.rows() << std::endl;

// 如果秩不足，直接退出
if (solver.rank() < K.rows()) {
    std::cerr << "Matrix is singular! Cannot solve uniquely." << std::endl;
    return -1;
}

// 求解
Eigen::VectorXd T = solver.solve(F);

if (solver.info() != Eigen::Success) {
    std::cerr << "Solving failed!" << std::endl;
    return -1;
}

// 打印结果
std::cout << "\n=== Temperature at each node ===" << std::endl;
for (int i = 0; i < T.size(); ++i) {
    std::cout << "Node " << i << ": " << T(i) << " °C" << std::endl;
}

writeVTK("result_4x4.vtk", mesh, T);

    return 0;
}