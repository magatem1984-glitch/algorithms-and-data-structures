# Лабораторная работа № 5

## Перегрузка операторов. Дружественные функции

**Вуз** — Северо-Кавказский федеральный университет  
**Направление** — Программная инженерия, 2 курс  
**Учебный год** — 2026/2027  
**Выполнил** — Темирханов Магомед Закриевич  
**Группа** — ПИЖ-б-о-25-1  
**Вариант** — 3, повышенный уровень  
**Язык программирования** — C++17

## 1. Цель работы

Реализовать класс разреженной матрицы и использовать перегрузку операторов для арифметики, сравнения, доступа к элементам и работы с потоками. Освоить применение дружественных функций и проверить обработку исключений.

## 2. Теоретическая часть

Перегрузка операторов позволяет определить, как стандартные операторы C++ работают с объектами пользовательского класса. Например, выражение `a + b` вызывает метод `a.operator+(b)`. Перегрузка сохраняет приоритет, ассоциативность и число операндов.

У метода левый операнд доступен через `*this`. Свободная функция получает оба операнда как параметры. Ключевое слово `friend` даёт такой функции доступ к закрытым полям класса. В этой работе дружественные функции используются для потокового ввода и вывода и для умножения матрицы на число в обоих порядках.

Разреженная матрица хранит только ненулевые элементы. В `std::map` ключом служит пара координат, а значением — элемент матрицы. Если координат нет среди ключей, соответствующий элемент равен нулю. Контейнер управляет памятью и копирует свои элементы, поэтому для класса подходят стандартные копирующие операции и деструктор.

## 3. Постановка задачи

Реализовать класс `SparseMatrix` с оптимизированным умножением. Предусмотреть конструкторы, геттеры и сеттеры, потоковый ввод и вывод, арифметические операторы, составное присваивание, сравнения, инкремент и декремент, операции `[]` и `()`, явные преобразования типов и обработку ошибок.

В программе используются квадратные матрицы и индексация с нуля. Оператор `[]` принимает линейный индекс по строкам, а оператор `()` принимает строку и столбец. Деление определено на скаляр. Инкремент прибавляет единичную матрицу, декремент вычитает её. При упорядочивании сначала сравниваются размеры, затем лексикографически сравниваются записи ненулевых элементов. Преобразование в `bool` проверяет наличие ненулевых элементов, преобразование в `double` возвращает след матрицы.

Формат ввода — размер матрицы, количество записей и тройки «строка, столбец, значение». Если координаты повторяются, остаётся последнее значение.

## 4. Листинг программы

### `SparseMatrix.h`

```cpp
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
```

### `SparseMatrix.cpp`

```cpp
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
```

### `main.cpp`

```cpp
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
```

## 5. Результаты работы программы

Сборка и запуск:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic SparseMatrix.cpp main.cpp -o lab5
./lab5
```

![Сборка и запуск программы SparseMatrix](result.png)

Произведение `A * B`, полученное при запуске:

```text
[14 12]
[15 18]
```

После последовательного выполнения `+=`, `-=`, `*=` и `/=` на копии `A` получилась матрица:

```text
[7 6]
[7.5 9]
```

Вызовы `A(0, 1)` и `A[1]` вернули `2`. След матрицы `A` равен `4`. В конце программа обработала три специально вызванных исключения: индекс вне матрицы, деление на ноль и умножение матриц разных размеров.

## 6. Анализ результатов

При умножении для каждого ненулевого `A[i, k]` программа находит через `lower_bound` начало строки `k` в матрице `B` и перебирает только её ненулевые элементы. Например, первый элемент произведения равен `1 · 4 + 2 · 5 = 14`. Последовательность составных операций даёт `(A * B) / 2`, что совпадает с выводом программы.

Префиксные `++A` и `--A` возвращают матрицу после изменения, постфиксные `A++` и `A--` возвращают прежнее состояние. В проверочной последовательности все четыре выражения выводят матрицу с диагональю `2, 4`. После двух прибавлений и двух вычитаний единичной матрицы исходная диагональ `1, 3` восстанавливается.

При записи через `A[index]` вспомогательный объект `Cell` вызывает `set()`. Запись нуля удаляет элемент из контейнера. Константная перегрузка `[]` возвращает значение для чтения.

| Этап умножения | Временная сложность |
|---|---|
| Поиск начала нужных строк в `B` | `O(a · log(b + 2))` |
| Обход ненулевых элементов и накопление произведений | `O(P · log(R + 2))` |

Здесь `a` и `b` — числа ненулевых элементов в `A` и `B`, `P` — число фактически вычисленных произведений, а `R` — максимальное число хранящихся элементов результата в ходе вычисления. Дополнительная память для результата составляет `O(R)`.

## 7. Ответы на контрольные вопросы

1. **Что такое перегрузка операторов?** Это определение поведения стандартных операторов для пользовательских типов. Например, для класса матрицы можно определить сложение и использовать выражение `a + b`.
2. **Какие операторы нельзя перегружать?** Например, `::`, `.`, `.*`, `?:`, `sizeof` и `typeid`.
3. **Чем метод отличается от дружественной функции?** У метода есть указатель `this`, и левый операнд выступает объектом вызова. Дружественная функция принимает операнды как параметры и получает доступ к закрытым членам.
4. **Когда удобны дружественные функции?** При потоковом вводе и выводе и при операциях с разными типами, например `2 * a` и `a * 2`.
5. **Чем отличаются формы инкремента?** `operator++()` возвращает ссылку на изменённый объект. `operator++(int)` принимает фиктивный параметр и возвращает копию прежнего значения.
6. **Почему `<<` и `>>` для потоков реализованы свободными функциями?** В `out << a` и `in >> a` левым операндом служит поток. Если объявить их методами `SparseMatrix`, слева должен будет стоять объект матрицы.
7. **Что такое дружественная функция?** Это свободная функция, которой класс через `friend` разрешает обращаться к членам с доступом `private` и `protected`. У неё нет указателя `this`.
8. **Когда используют дружественные классы?** Когда два тесно связанных класса должны совместно работать с деталями реализации. Например, `SparseMatrix` может вызвать закрытый конструктор своего вспомогательного класса `Cell`.
9. **Как перегрузить преобразование типа?** Объявить метод вида `explicit operator double() const`. Отдельный возвращаемый тип перед именем не указывается. В работе преобразование вызывается через `static_cast<double>(a)`.
10. **Как перегрузить `[]`?** Определить `operator[](index)` и проверить границы. Для записи можно вернуть ссылку на элемент или вспомогательный объект, как `Cell` в этой работе.
11. **Что такое функтор?** Объект, который можно вызвать через круглые скобки благодаря `operator()`. В этой работе выражение `a(i, j)` читает элемент по двум координатам.
12. **Как перегрузить `new` и `delete`?** Определить `operator new(std::size_t)` для выделения памяти и соответствующий `operator delete(void*)` для освобождения. Для массивов существуют отдельные формы `operator new[]` и `operator delete[]`.
13. **Какие проблемы возникают с `&&`, `||` и запятой?** Перегруженные `&&` и `||` вычисляют оба операнда, поэтому короткого замыкания нет. Для перегруженной запятой результат задаёт реализация оператора, а встроенная запятая возвращает результат правого выражения.
14. **Что такое правило трёх?** Класс, который напрямую владеет ресурсом, обычно должен определить деструктор, конструктор копирования и копирующее присваивание. В этой работе памятью управляет `std::map`, поэтому подходят стандартные операции.
15. **Как работает перегруженный `->`?** Он возвращает указатель либо объект, для которого снова вызывается `operator->`. Так реализуется доступ к членам через умные указатели и вспомогательные объекты.

## 8. Вывод

Реализовал класс разреженной матрицы с перегруженными операторами, дружественными функциями и обработкой исключений. Проверил на двух матрицах арифметические операции, сравнения, доступ по индексу и преобразования типов. При умножении программа обрабатывает только подходящие ненулевые элементы, а при записи нуля удаляет соответствующую запись из контейнера.