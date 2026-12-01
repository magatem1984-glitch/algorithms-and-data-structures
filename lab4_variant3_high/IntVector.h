#ifndef INT_VECTOR_H_
#define INT_VECTOR_H_

#include <iosfwd>

class IntVector {
 public:
  IntVector();
  explicit IntVector(int size);
  IntVector(int size, int value);
  IntVector(const IntVector& other);
  IntVector(IntVector&& other) noexcept;
  ~IntVector();

  IntVector& operator=(const IntVector& other);
  IntVector& operator=(IntVector&& other) noexcept;

  int& operator[](int index);
  const int& operator[](int index) const;

  int getSize() const;
  int getCapacity() const;
  bool isEmpty() const;

  void pushBack(int value);
  void popBack();
  void insert(int index, int value);
  void remove(int index);
  void clear();
  void resize(int new_size);

  int find(int value) const;
  long long sum() const;
  double average() const;
  void print(std::ostream& out) const;

  IntVector operator+(const IntVector& other) const;
  IntVector operator*(int factor) const;

 private:
  void checkIndex(int index) const;
  void ensureCapacity(int required);

  int* data_ = nullptr;
  int size_ = 0;
  int capacity_ = 0;
};

#endif