#include <iostream>
#include <sstream>
#include <stdexcept>

#include "SparseMatrix.h"

int main() {
  SparseMatrix a(2);
  a.set(0, 0, 1);
  a[1] = 2;
  a[3] = 3;

  // Размер, число записей, затем тройки: строка, столбец, значение.
  std::istringstream input("2 3  0 0 4  1 0 5  1 1 6");
  SparseMatrix b;
  if (!(input >> b)) {
    std::cerr << "Ошибка ввода матрицы\n";
    return 1;
  }

  std::cout << "Матрица A:\n" << a;
  std::cout << "Матрица B:\n" << b;
  std::cout << "A + B:\n" << a + b;
  std::cout << "A - B:\n" << a - b;
  std::cout << "A * B:\n" << a * b;
  std::cout << "2 * A:\n" << 2.0 * a;
  std::cout << "A / 2:\n" << a / 2.0;

  SparseMatrix c(a);
  c += b;
  c -= b;
  c *= b;
  c /= 2.0;
  std::cout << "После +=, -=, *= и /=:\n" << c;

  const SparseMatrix& view = a;
  std::cout << "Размер A: " << a.getSize() << '\n';
  std::cout << "A(0, 1): " << a(0, 1) << '\n';
  std::cout << "A[1]: " << view[1] << '\n';
  std::cout << "След A: " << static_cast<double>(a) << '\n';
  std::cout << "A ненулевая: " << (static_cast<bool>(a) ? "да" : "нет")
            << '\n';

  std::cout << "A == B: " << (a == b ? "да" : "нет")
            << ", A != B: " << (a != b ? "да" : "нет") << '\n';
  std::cout << "A < B: " << (a < b ? "да" : "нет")
            << ", A > B: " << (a > b ? "да" : "нет") << '\n';
  std::cout << "A <= B: " << (a <= b ? "да" : "нет")
            << ", A >= B: " << (a >= b ? "да" : "нет") << '\n';

  std::cout << "++A:\n" << ++a;
  std::cout << "A++ возвращает:\n" << a++;
  std::cout << "--A:\n" << --a;
  std::cout << "A-- возвращает:\n" << a--;
  std::cout << "A после инкрементов и декрементов:\n" << a;

  try {
    std::cout << view[4] << '\n';
  } catch (const std::out_of_range& error) {
    std::cout << "Ошибка: " << error.what() << '\n';
  }

  try {
    std::cout << a / 0.0;
  } catch (const std::domain_error& error) {
    std::cout << "Ошибка: " << error.what() << '\n';
  }

  try {
    std::cout << a * SparseMatrix(3);
  } catch (const std::invalid_argument& error) {
    std::cout << "Ошибка: " << error.what() << '\n';
  }
}