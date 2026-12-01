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