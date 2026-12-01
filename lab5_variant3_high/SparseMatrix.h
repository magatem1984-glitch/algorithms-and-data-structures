#ifndef SPARSE_MATRIX_H_
#define SPARSE_MATRIX_H_

#include <iosfwd>
#include <map>
#include <utility>

class SparseMatrix {
 public:
  class Cell {
   public:
    operator double() const;
    Cell& operator=(double value);
    Cell& operator=(const Cell& other);

   private:
    friend class SparseMatrix;

    Cell(SparseMatrix& matrix, int row, int col);

    SparseMatrix& matrix_;
    int row_;
    int col_;
  };

  SparseMatrix();
  explicit SparseMatrix(int size);
  SparseMatrix(const SparseMatrix& other) = default;
  SparseMatrix& operator=(const SparseMatrix& other) = default;
  ~SparseMatrix() = default;

  int getSize() const;
  double get(int row, int col) const;
  void set(int row, int col, double value);

  double operator()(int row, int col) const;
  Cell operator[](long long index);
  double operator[](long long index) const;

  explicit operator bool() const;
  explicit operator double() const;

  SparseMatrix operator+(const SparseMatrix& other) const;
  SparseMatrix operator-(const SparseMatrix& other) const;
  SparseMatrix operator*(const SparseMatrix& other) const;
  SparseMatrix operator/(double scalar) const;

  SparseMatrix& operator+=(const SparseMatrix& other);
  SparseMatrix& operator-=(const SparseMatrix& other);
  SparseMatrix& operator*=(const SparseMatrix& other);
  SparseMatrix& operator/=(double scalar);

  SparseMatrix& operator++();
  SparseMatrix operator++(int);
  SparseMatrix& operator--();
  SparseMatrix operator--(int);

  bool operator==(const SparseMatrix& other) const;
  bool operator!=(const SparseMatrix& other) const;
  bool operator<(const SparseMatrix& other) const;
  bool operator>(const SparseMatrix& other) const;
  bool operator<=(const SparseMatrix& other) const;
  bool operator>=(const SparseMatrix& other) const;

  friend SparseMatrix operator*(const SparseMatrix& matrix, double scalar);
  friend SparseMatrix operator*(double scalar, const SparseMatrix& matrix);

  friend std::ostream& operator<<(std::ostream& out,
                                  const SparseMatrix& matrix);
  friend std::istream& operator>>(std::istream& in, SparseMatrix& matrix);

 private:
  using Position = std::pair<int, int>;

  void checkPosition(int row, int col) const;
  void checkSize(const SparseMatrix& other) const;
  Position positionOf(long long index) const;
  SparseMatrix& shiftDiagonal(double delta);

  int size_ = 0;
  std::map<Position, double> values_;
};

#endif