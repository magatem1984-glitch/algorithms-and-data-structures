# Лабораторная работа № 4

## Реализация класса «Динамический массив целых чисел»

**Вуз** — Северо-Кавказский федеральный университет  
**Направление** — Программная инженерия, 2 курс  
**Учебный год** — 2026/2027  
**Выполнил** — Темирханов Магомед Закриевич  
**Группа** — ПИЖ-б-о-25-1  
**Вариант** — 3, продвинутый уровень  
**Язык программирования** — C++17

## 1. Цель работы

Реализовать класс динамического массива и отработать управление памятью, копирование и перемещение объектов, перегрузку операторов и обработку исключений.

## 2. Теоретическая часть

Класс хранит указатель на динамический массив, размер и ёмкость. Размер показывает, сколько элементов находится в векторе. Ёмкость показывает, сколько элементов помещается в уже выделенную память.

Память под массив выделяется с помощью `new[]` и освобождается с помощью `delete[]`. Правило трёх включает деструктор, конструктор копирования и копирующее присваивание. Правило пяти добавляет конструктор перемещения и присваивание перемещением.

При копировании создаётся отдельный массив. При перемещении владение уже выделенным массивом переходит к другому объекту. Исходный объект становится пустым и остаётся пригодным для дальнейшей работы.

## 3. Постановка задачи

Реализовать класс `IntVector` с основными операциями динамического массива и правилом пяти. Для варианта 3 реализовать методы `sum()` и `average()`, оператор `+` для сцепления векторов и оператор `*` для умножения вектора на целое число. Ошибки обрабатывать исключениями.

Оператор `+` сохраняет порядок элементов обоих векторов. Оператор `*` возвращает новый вектор, каждый элемент которого равен произведению соответствующего элемента исходного вектора на множитель.

## 4. Листинг программы

### `IntVector.h`

```cpp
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
```

### `IntVector.cpp`

```cpp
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
```

### `main.cpp`

```cpp
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

#include "IntVector.h"

void show(const char* label, const IntVector& vector) {
  std::cout << label;
  vector.print(std::cout);
  std::cout << '\n';
}

int main() {
  IntVector empty;
  std::cout << "Вектор пуст: " << (empty.isEmpty() ? "да" : "нет") << '\n';
  show("Вектор из нулей: ", IntVector(2));

  IntVector a(3, 2);
  a[1] = 5;
  a.pushBack(7);
  a.popBack();
  a.insert(1, 4);
  a.remove(2);
  show("Вектор A: ", a);
  std::cout << "Размер: " << a.getSize()
            << ", ёмкость: " << a.getCapacity() << '\n';
  std::cout << "Индекс числа 4: " << a.find(4) << '\n';
  std::cout << "Сумма: " << a.sum() << '\n';
  std::cout << "Среднее: " << a.average() << '\n';

  IntVector copy(a);
  copy[0] = 9;
  show("Копия: ", copy);
  show("Оригинал: ", a);

  IntVector assigned;
  assigned = copy;
  const IntVector& alias = assigned;
  assigned = alias;
  std::cout << "Первый элемент после самоприсваивания: " << alias[0] << '\n';

  IntVector moved(std::move(copy));
  empty = std::move(assigned);
  show("После конструктора перемещения: ", moved);
  show("После присваивания перемещением: ", empty);

  const bool sources_empty = copy.isEmpty() && assigned.isEmpty();
  std::cout << "Исходные векторы пусты: "
            << (sources_empty ? "да" : "нет") << '\n';

  show("Сцепление векторов: ", a + moved);
  show("Умножение на 3: ", a * 3);

  moved.resize(5);
  show("После изменения размера: ", moved);
  moved.clear();
  show("После очистки: ", moved);

  try {
    std::cout << a[a.getSize()] << '\n';
  } catch (const std::out_of_range& error) {
    std::cout << error.what() << '\n';
  }

  try {
    show("Результат умножения: ",
         IntVector(1, std::numeric_limits<int>::max()) * 2);
  } catch (const std::overflow_error& error) {
    std::cout << error.what() << '\n';
  }
}
```

## 5. Результаты работы программы

Сборка и запуск:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic IntVector.cpp main.cpp -o lab4
./lab4
```
![Сборка и запуск программы](result.png)

## 6. Анализ результатов

Для вектора `[2 4 2]` сумма равна 8, а среднее равно `8 / 3`. При изменении первого элемента копии на 9 исходный вектор сохраняет значение 2. После перемещения в исходных объектах не остаётся элементов. Проверки в конце программы специально вызывают выход за границы и переполнение при умножении, чтобы показать обработку исключений.

При расширении массива память выделяется до освобождения старого блока. Если выделение памяти завершится исключением, старые данные сохранятся. При умножении промежуточный результат вычисляется в `long long` и проверяется перед преобразованием в `int`.

| Операция | Время |
|---|---|
| Доступ по индексу, получение размера и ёмкости, `clear`, `popBack` | O(1) |
| `pushBack` | O(1) амортизированно, O(n) при переносе элементов |
| `insert`, `remove`, `find`, `sum`, `average`, умножение | O(n) |
| Сцепление векторов длины n и m | O(n + m) |
| Конструктор перемещения и присваивание перемещением | O(1) |

## 7. Ответы на контрольные вопросы

1. **Что такое динамическая память?** Она выделяется во время выполнения программы. Её можно освободить, когда данные больше не нужны. Память объектов со статическим временем хранения выделена на всё время работы программы.
2. **Для чего нужны `new[]` и `delete[]`?** `new[]` выделяет память под массив и возвращает указатель на его первый элемент. `delete[]` освобождает массив, выделенный через `new[]`.
3. **Что такое правило трёх?** Классу, который напрямую владеет ресурсом, нужно определить деструктор, конструктор копирования и копирующее присваивание. Так экземпляры класса корректно освобождают ресурс и получают независимые копии при копировании.
4. **Чем конструктор копирования отличается от присваивания?** Конструктор создаёт новый объект. Присваивание обновляет существующий объект и учитывает ресурс, которым тот уже владеет.
5. **Что произойдёт при неявном копировании указателя?** Два объекта будут хранить один адрес. При уничтожении оба попытаются освободить один и тот же массив, что приводит к неопределённому поведению.
6. **Зачем нужен список инициализации?** Он инициализирует поля до выполнения тела конструктора. Он необходим для ссылочных и константных полей, если их начальные значения не заданы в объявлении.
7. **Что такое `this`?** Это указатель на объект, для которого вызван метод. В операторе присваивания `this` сравнивают с адресом правого операнда, а `*this` возвращают как ссылку на результат.
8. **Зачем проверять самоприсваивание?** Проверка позволяет оставить объект в прежнем состоянии и избежать лишнего копирования. При перемещающем присваивании она также предотвращает освобождение собственного массива перед попыткой забрать его у самого себя.
9. **В каком порядке вызываются деструкторы локальных объектов?** При выходе из области видимости они вызываются в порядке, обратном завершению конструирования объектов.
10. **Чем глубокая копия отличается от поверхностной?** Глубокая копия создаёт отдельный массив с теми же элементами. Поверхностная копирует адрес массива.
11. **Чем `reserve` отличается от `resize`?** `reserve` увеличивает ёмкость без изменения размера. `resize` меняет число элементов и при необходимости увеличивает ёмкость.
12. **Как организовать автоматическое расширение?** Если свободное место закончилось, выделить более крупный массив, скопировать в него элементы и освободить старый. При удвоении ёмкости добавление в конец занимает O(1) амортизированно.
13. **Что такое RAII?** Это управление ресурсом через время жизни объекта. В `IntVector` память освобождается деструктором, в том числе при выходе из области видимости из-за исключения.
14. **Когда возможна утечка памяти?** Например, если перезаписать единственный указатель на выделенный массив до его освобождения. После этого адрес массива будет потерян.
15. **Что такое `const`-методы?** Такие методы можно вызывать у константных объектов. В работе они используются для чтения элементов, поиска, вывода, вычисления суммы и среднего.

## 8. Вывод

Реализован класс динамического массива с правилом пяти. Глубокое копирование позволяет изменять копию независимо от оригинала, а перемещение передаёт владение памятью. Для варианта 3 реализованы сумма, среднее, сцепление векторов и умножение на число.