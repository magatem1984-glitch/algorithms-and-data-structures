#include "SparseMatrix.h"

#include <cmath>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <tuple>

SparseMatrix::SparseMatrix() = default;

SparseMatrix::SparseMatrix(int size) : size_(size) {
  if (size < 0) {
    throw std::invalid_argument("Размер матрицы не может быть отрицательным");
  }
}

int SparseMatrix::getSize() const {
  return size_;
}

void SparseMatrix::checkPosition(int row, int col) const {
  if (row < 0 || row >= size_ || col < 0 || col >= size_) {
    throw std::out_of_range("Координаты вне матрицы");
  }
}

void SparseMatrix::checkSize(const SparseMatrix& other) const {
  if (size_ != other.size_) {
    throw std::invalid_argument("Размеры матриц не совпадают");
  }
}

SparseMatrix::Position SparseMatrix::positionOf(long long index) const {
  if (index < 0 || index >= 1LL * size_ * size_) {
    throw std::out_of_range("Индекс вне матрицы");
  }

  return {static_cast<int>(index / size_),
          static_cast<int>(index % size_)};
}

double SparseMatrix::get(int row, int col) const {
  checkPosition(row, col);
  auto it = values_.find({row, col});
  return it == values_.end() ? 0.0 : it->second;
}

void SparseMatrix::set(int row, int col, double value) {
  checkPosition(row, col);
  if (!std::isfinite(value)) {
    throw std::invalid_argument("Значение должно быть конечным");
  }

  if (value == 0.0) {
    values_.erase({row, col});
  } else {
    values_[{row, col}] = value;
  }
}

double SparseMatrix::operator()(int row, int col) const {
  return get(row, col);
}

SparseMatrix::Cell::Cell(SparseMatrix& matrix, int row, int col)
    : matrix_(matrix), row_(row), col_(col) {}

SparseMatrix::Cell::operator double() const {
  return matrix_.get(row_, col_);
}

SparseMatrix::Cell& SparseMatrix::Cell::operator=(double value) {
  matrix_.set(row_, col_, value);
  return *this;
}

SparseMatrix::Cell& SparseMatrix::Cell::operator=(const Cell& other) {
  return *this = static_cast<double>(other);
}

SparseMatrix::Cell SparseMatrix::operator[](long long index) {
  auto [row, col] = positionOf(index);
  return Cell(*this, row, col);
}

double SparseMatrix::operator[](long long index) const {
  auto [row, col] = positionOf(index);
  return get(row, col);
}

SparseMatrix::operator bool() const {
  return !values_.empty();
}

SparseMatrix::operator double() const {
  double trace = 0.0;
  for (const auto& [pos, value] : values_) {
    if (pos.first == pos.second) {
      trace += value;
    }
  }
  return trace;
}

SparseMatrix SparseMatrix::operator+(const SparseMatrix& other) const {
  checkSize(other);
  SparseMatrix result(*this);

  for (const auto& [pos, value] : other.values_) {
    auto [row, col] = pos;
    result.set(row, col, result.get(row, col) + value);
  }
  return result;
}

SparseMatrix SparseMatrix::operator-(const SparseMatrix& other) const {
  checkSize(other);
  return *this + other * -1.0;
}

SparseMatrix SparseMatrix::operator*(const SparseMatrix& other) const {
  checkSize(other);
  SparseMatrix result(size_);

  for (const auto& [pos, left] : values_) {
    auto [row, k] = pos;

    // Для A[row, k] берём только ненулевые элементы строки k матрицы B.
    auto it = other.values_.lower_bound({k, 0});
    while (it != other.values_.end() && it->first.first == k) {
      int col = it->first.second;
      result.set(row, col, result.get(row, col) + left * it->second);
      ++it;
    }
  }
  return result;
}

SparseMatrix operator*(const SparseMatrix& matrix, double scalar) {
  if (!std::isfinite(scalar)) {
    throw std::invalid_argument("Множитель должен быть конечным");
  }

  SparseMatrix result(matrix.size_);
  for (const auto& [pos, value] : matrix.values_) {
    result.set(pos.first, pos.second, value * scalar);
  }
  return result;
}

SparseMatrix operator*(double scalar, const SparseMatrix& matrix) {
  return matrix * scalar;
}

SparseMatrix SparseMatrix::operator/(double scalar) const {
  if (!std::isfinite(scalar) || scalar == 0.0) {
    throw std::domain_error("Делитель должен быть конечным и ненулевым");
  }

  SparseMatrix result(size_);
  for (const auto& [pos, value] : values_) {
    result.set(pos.first, pos.second, value / scalar);
  }
  return result;
}

SparseMatrix& SparseMatrix::operator+=(const SparseMatrix& other) {
  return *this = *this + other;
}

SparseMatrix& SparseMatrix::operator-=(const SparseMatrix& other) {
  return *this = *this - other;
}

SparseMatrix& SparseMatrix::operator*=(const SparseMatrix& other) {
  return *this = *this * other;
}

SparseMatrix& SparseMatrix::operator/=(double scalar) {
  return *this = *this / scalar;
}

SparseMatrix& SparseMatrix::shiftDiagonal(double delta) {
  SparseMatrix result(*this);
  for (int i = 0; i < size_; ++i) {
    result.set(i, i, result.get(i, i) + delta);
  }

  values_.swap(result.values_);
  return *this;
}

SparseMatrix& SparseMatrix::operator++() {
  return shiftDiagonal(1.0);
}

SparseMatrix SparseMatrix::operator++(int) {
  SparseMatrix old(*this);
  ++(*this);
  return old;
}

SparseMatrix& SparseMatrix::operator--() {
  return shiftDiagonal(-1.0);
}

SparseMatrix SparseMatrix::operator--(int) {
  SparseMatrix old(*this);
  --(*this);
  return old;
}

bool SparseMatrix::operator==(const SparseMatrix& other) const {
  return size_ == other.size_ && values_ == other.values_;
}

bool SparseMatrix::operator!=(const SparseMatrix& other) const {
  return !(*this == other);
}

bool SparseMatrix::operator<(const SparseMatrix& other) const {
  return std::tie(size_, values_) < std::tie(other.size_, other.values_);
}

bool SparseMatrix::operator>(const SparseMatrix& other) const {
  return other < *this;
}

bool SparseMatrix::operator<=(const SparseMatrix& other) const {
  return !(other < *this);
}

bool SparseMatrix::operator>=(const SparseMatrix& other) const {
  return !(*this < other);
}

std::ostream& operator<<(std::ostream& out, const SparseMatrix& matrix) {
  for (int row = 0; row < matrix.size_; ++row) {
    out << '[';
    for (int col = 0; col < matrix.size_; ++col) {
      if (col > 0) {
        out << ' ';
      }
      out << matrix.get(row, col);
    }
    out << "]\n";
  }
  return out;
}

std::istream& operator>>(std::istream& in, SparseMatrix& matrix) {
  int size, count;
  if (!(in >> size >> count)) {
    return in;
  }

  if (size < 0 || count < 0 || count > 1LL * size * size) {
    in.setstate(std::ios::failbit);
    return in;
  }

  // Старую матрицу заменяем только после чтения всех записей.
  SparseMatrix result(size);
  for (int i = 0; i < count; ++i) {
    int row, col;
    double value;
    if (!(in >> row >> col >> value)) {
      return in;
    }
    if (row < 0 || row >= size || col < 0 || col >= size ||
        !std::isfinite(value)) {
      in.setstate(std::ios::failbit);
      return in;
    }

    result.set(row, col, value);
  }

  matrix.values_.swap(result.values_);
  matrix.size_ = size;
  return in;
}