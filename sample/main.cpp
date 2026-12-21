// Three masses in the plane, in a row between springs, the first one tied to a wall: the stiffness matrix by blocks of
// 2 x 2, a block for each pair of masses with a spring, solved by Eigen for the displacements under a force. It ends
// with 0 when the result is the expected one.

#include <csBlockMatrix/DenseMatrixBlock_impl.hpp>
#include <csBlockMatrix/SparseCoeffMatrixBlock_impl.hpp>
#include <csBlockMatrix/SparsityPattern.hpp>

#include <Eigen/Core>
#include <Eigen/SparseCholesky>

#include <iostream>
#include <memory>

namespace {

constexpr int kMasses = 3;
constexpr int kSize = 2;

// the blocks: 2 x 2, known to the compiler; how many: known when it runs
using Stiffness = csBlockMatrix::SparseCoeffMatrixBlock<double, csBlockMatrix::ColMajor, kSize, kSize>;
using DenseStiffness = csBlockMatrix::DenseMatrixBlock<double, kSize, kSize>;
using Pattern = csBlockMatrix::SparsityPattern<csBlockMatrix::ColMajor>;

// a spring of stiffness 1 along x and 2 along y before each mass
template <class Matrix> void addSprings(Matrix &matrix) {
  const Eigen::Matrix2d spring = Eigen::Vector2d(1.0, 2.0).asDiagonal();
  matrix.setZero();
  for (int i = 0; i < kMasses; ++i) {
    matrix.block(i, i) += spring;
    if (i > 0) {
      matrix.block(i - 1, i - 1) += spring;
      matrix.block(i - 1, i) -= spring;
      matrix.block(i, i - 1) -= spring;
    }
  }
}

} // namespace

int main() {
  const auto pattern = std::make_shared<Pattern>(kMasses, kMasses);
  pattern->setDiagonal();
  for (int i = 1; i < kMasses; ++i) {
    pattern->add(i - 1, i);
    pattern->add(i, i - 1);
  }
  Stiffness stiffness(Stiffness::BlockDescriptor(kSize, kMasses, kSize, kMasses), pattern);
  addSprings(stiffness);
  std::cout << stiffness.nonZeroBlocks() << " blocks of " << kMasses * kMasses << '\n';

  DenseStiffness dense(DenseStiffness::BlockDescriptor(kSize, kMasses, kSize, kMasses));
  addSprings(dense);
  const bool same = (Eigen::MatrixXd(stiffness.mat()) - dense.mat()).norm() < 1e-12;
  std::cout << "sparse and dense: " << (same ? "passed" : "FAILED") << '\n';

  // the last mass pulled along x and y: each spring is stretched by 1 and by 1
  Eigen::VectorXd force = Eigen::VectorXd::Zero(kSize * kMasses);
  force.tail<kSize>() << 1.0, 2.0;
  const Eigen::SimplicialLDLT<Eigen::SparseMatrix<double>> solver(stiffness.mat());
  const Eigen::VectorXd displacements = solver.solve(force);
  std::cout << "displacements: " << displacements.transpose() << '\n';
  Eigen::VectorXd expected(kSize * kMasses);
  expected << 1.0, 1.0, 2.0, 2.0, 3.0, 3.0;
  const bool solved = (displacements - expected).norm() < 1e-9;
  std::cout << "solution: " << (solved ? "passed" : "FAILED") << '\n';

  std::cout << (same && solved ? "csBlockMatrix: passed" : "csBlockMatrix: FAILED") << '\n';
  return same && solved ? 0 : 1;
}
