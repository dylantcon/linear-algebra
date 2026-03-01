#include "container.h"
#include "vector.h"
#include <iosfwd>

/* MATRIX.H */

/* The header file for the Matrix class.
 * Can represent:
 * - regular coefficient matrices
 * - augmented matrices, homogenous and nonhomogenous
 * - all partition schemes for a given m by n matrix,
 *    - an example use case is representing Gauss-Jordan Elimination.
 *    - enables representing all partition-based tricks, like LU factorization.
 *
 * - the class includes methods for:
 *    - row reduction of a matrix to row echelon form (including RREF)
 *    - calculating the determinant of a matrix
 *    - applying linear transformations to a matrix
 *    - characterizing linear transformations
 *    - determining invertibility of a matrix
 *    - calculating the eigenvalues of a matrix
 *    - calculating the eigenvectors of a matrix
 *    - determining if a matrix's spanning set contains some vector
 **/

#ifndef __MATRIX_H
#define __MATRIX_H
namespace Containers::Matrix
{
  class Matrix
  {
    public:
      Matrix();
      Matrix(size_t m, size_t n);
      Matrix(size_t n);
      Matrix(vector<Vector> vecs, bool asColumns);

      ~Matrix();
      Matrix(const Matrix &matrix);
      Matrix &operator=(const Matrix &rhs);

      Matrix &operator+=(const Matrix &rhs);
      Matrix &operator-=(const Matrix &rhs);
      Matrix &operator*=(const Matrix &rhs);

      friend std::ostream &operator<<(std::ostream &os, const Matrix &m);
      friend std::istream &operator>>(std::istream &is, Matrix &m);

      friend Matrix operator+(Matrix lhs, const Matrix &rhs);
      friend Matrix operator-(Matrix lhs, const Matrix &rhs);
      friend Matrix operator*(Matrix lhs, const Matrix &rhs);

      static Matrix getRandom(size_t m, size_t n);
      static Matrix getRandomSquare(size_t n);

      void addVerticalPartition(int idxAfterGap);
      void addHorizontalPartition(int idxAfterGap);

      void appendMatrix(bool withPartition);
      void appendVector(bool withPartition);

      void prependMatrix(bool withPartition);
      void prependVector(bool withPartition);

      void replaceRow(int tarIdx, int oprIdx, double sclTar, double sclOpr);
      void interchangeRow(int tarIdx, int oprIdx);
      void scaleRow(int tarIdx, double sclTar);

      static Matrix getRowEchelon(const Matrix &m);
      static Matrix getReducedRowEchelon(const Matrix &m);

      void toREF();
      void toRREF();

      bool isSquare();
      bool isInvertible();
      bool isDiagonalizable();

      const Vector &getRowAsVector(size_t m);
      const Vector &getColumnAsVector(size_t n);

      vector<Vector> getColumns();
      vector<Vector> getRows();

      Vector getEigenvalues();
      vector<Vector> getEigenvectors();

      static Matrix getTranspose(const Matrix &m);
      static Matrix getAdjugate(const Matrix &m);
      static Matrix getInverse(const Matrix &m);

      void toTranspose();
      void toAdjugate();
      void toInverse();

      int determinant();
      int rank();

      int dimensionOfKernel();
      int dimensionOfRange();

      static Matrix getIdentityMatrix(size_t n);

    private:
      size_t rows;
      size_t cols;

      double **matrix;

      PartitionList hPars;
      PartitionList vPars;
  }
}
#endif
