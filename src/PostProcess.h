// src/PostProcess.h
#pragma once
#include <string>
#include "Mesh.h"
#include <Eigen/Dense>

// 将求解结果写入 VTK 文件（可用 ParaView 打开）
void writeVTK(const std::string& filename, const Mesh& mesh, const Eigen::VectorXd& temperature);