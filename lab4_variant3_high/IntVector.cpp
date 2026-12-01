#include "IntVector.h"

#include <algorithm>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <utility>

IntVector::IntVector() = default;

IntVector::IntVector(int size) : IntVector(size, 0) {}

IntVector::IntVector(int size, int value) {
  if (size < 0) {
    throw std::invalid_argument("Размер не может быть отрицательным");
  }

  if (size > 0) {
    data_ = new int[size];
    std::fill_n(data_, size, value);
  }
  size_ = size;
  capacity_ = size;
}

IntVector::IntVector(const IntVector& other)
    : size_(other.size_), capacity_(other.capacity_) {
  if (capacity_ > 0) {
    data_ = new int[capacity_];
    std::copy_n(other.data_, size_, data_);
  }
}

IntVector::IntVector(IntVector&& other) noexcept
    : data_(std::exchange(other.data_, nullptr)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

IntVector::~IntVector() {
  delete[] data_;
}

IntVector& IntVector::operator=(const IntVector& other) {
  if (this != &other) {
    // Создаём копию до освобождения старого массива.
    IntVector copy(other);
    *this = std::move(copy);
  }
  return *this;
}

IntVector& IntVector::operator=(IntVector&& other) noexcept {
  if (this != &other) {
    delete[] data_;
    data_ = std::exchange(other.data_, nullptr);
    size_ = std::exchange(other.size_, 0);
    capacity_ = std::exchange(other.capacity_, 0);
  }
  return *this;
}

void IntVector::checkIndex(int index) const {
  if (index < 0 || index >= size_) {
    throw std::out_of_range("Индекс вне диапазона");
  }
}

int& IntVector::operator[](int index) {
  checkIndex(index);
  return data_[index];
}

const int& IntVector::operator[](int index) const {
  checkIndex(index);
  return data_[index];
}

int IntVector::getSize() const {
  return size_;
}

int IntVector::getCapacity() const {
  return capacity_;
}

bool IntVector::isEmpty() const {
  return size_ == 0;
}

void IntVector::ensureCapacity(int required) {
  if (required <= capacity_) {
    return;
  }

  const int limit = std::numeric_limits<int>::max();
  const int doubled = capacity_ <= limit / 2 ? capacity_ * 2 : limit;
  const int new_capacity = std::max(required, doubled);

  // Старый массив сохраняется, пока не выделена новая память.
  int* new_data = new int[new_capacity];
  if (size_ > 0) {
    std::copy_n(data_, size_, new_data);
  }
  delete[] data_;
  data_ = new_data;
  capacity_ = new_capacity;
}

void IntVector::pushBack(int value) {
  insert(size_, value);
}

void IntVector::popBack() {
  if (isEmpty()) {
    throw std::out_of_range("Нельзя удалить элемент из пустого вектора");
  }
  --size_;
}

void IntVector::insert(int index, int value) {
  if (index < 0 || index > size_) {
    throw std::out_of_range("Индекс вне диапазона");
  }
  if (size_ == std::numeric_limits<int>::max()) {
    throw std::length_error("Размер вектора слишком велик");
  }

  ensureCapacity(size_ + 1);
  for (int i = size_; i > index; --i) {
    data_[i] = data_[i - 1];
  }
  data_[index] = value;
  ++size_;
}

void IntVector::remove(int index) {
  checkIndex(index);
  for (int i = index; i < size_ - 1; ++i) {
    data_[i] = data_[i + 1];
  }
  --size_;
}

void IntVector::clear() {
  size_ = 0;
}

void IntVector::resize(int new_size) {
  if (new_size < 0) {
    throw std::invalid_argument("Размер не может быть отрицательным");
  }

  ensureCapacity(new_size);
  for (int i = size_; i < new_size; ++i) {
    data_[i] = 0;
  }
  size_ = new_size;
}

int IntVector::find(int value) const {
  for (int i = 0; i < size_; ++i) {
    if (data_[i] == value) {
      return i;
    }
  }
  return -1;
}

long long IntVector::sum() const {
  long long result = 0;
  for (int i = 0; i < size_; ++i) {
    result += data_[i];
  }
  return result;
}

double IntVector::average() const {
  if (isEmpty()) {
    throw std::domain_error("Среднее пустого вектора не определено");
  }
  return static_cast<double>(sum()) / size_;
}

void IntVector::print(std::ostream& out) const {
  out << '[';
  for (int i = 0; i < size_; ++i) {
    if (i > 0) {
      out << ' ';
    }
    out << data_[i];
  }
  out << ']';
}

IntVector IntVector::operator+(const IntVector& other) const {
  if (other.size_ > std::numeric_limits<int>::max() - size_) {
    throw std::length_error("Размер вектора слишком велик");
  }

  IntVector result(size_ + other.size_);
  for (int i = 0; i < size_; ++i) {
    result.data_[i] = data_[i];
  }
  for (int i = 0; i < other.size_; ++i) {
    result.data_[size_ + i] = other.data_[i];
  }
  return result;
}

IntVector IntVector::operator*(int factor) const {
  IntVector result(size_);
  for (int i = 0; i < size_; ++i) {
    const long long value = 1LL * data_[i] * factor;
    if (value < std::numeric_limits<int>::min() ||
        value > std::numeric_limits<int>::max()) {
      throw std::overflow_error("Переполнение целого числа");
    }
    result.data_[i] = static_cast<int>(value);
  }
  return result;
}