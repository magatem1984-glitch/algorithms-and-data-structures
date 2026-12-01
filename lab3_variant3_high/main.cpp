#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

class Date3 {
 private:
  int day = 1;
  int month = 1;
  int year = 2000;
  inline static int created = 0;

  static int daysInMonth(int m, int y) {
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
    return days[m - 1] + (m == 2 && leap);
  }

 public:
  bool setDate(int d, int m, int y) {
    if (y < 1 || y > 9999 || m < 1 || m > 12 ||
      d < 1 || d > daysInMonth(m, y)) {
      return false;
    }
    day = d;
    month = m;
    year = y;
    return true;
  }

  Date3() {
    ++created;
  }

  Date3(int d, int m, int y) : Date3() {
    setDate(d, m, y);
  }

  Date3(const Date3& other)
    : day(other.day), month(other.month), year(other.year) {
    ++created;
  }

  ~Date3() {
    std::cout << "Уничтожена дата " << info() << '\n';
  }

  int getDay() const {
    return day;
  }
  int getMonth() const {
    return month;
  }
  int getYear() const {
    return year;
  }

  bool setDay(int d) {
    return setDate(d, month, year);
  }
  bool setMonth(int m) {
    return setDate(day, m, year);
  }
  bool setYear(int y) {
    return setDate(day, month, y);
  }

  bool dayEqualsMonth() const {
    return day == month;
  }

  bool addMonth() {
    if (year == 9999 && month == 12) {
      return false;
    }
    int nextMonth = month == 12 ? 1 : month + 1;
    int nextYear = year + (month == 12);

    // Если такого дня в новом месяце нет, берём последний день.
    int nextDay = std::min(day, daysInMonth(nextMonth, nextYear));
    return setDate(nextDay, nextMonth, nextYear);
  }

  std::string info() const {
    std::ostringstream out;
    out << std::setfill('0') << std::setw(2) << day << '.'
      << std::setw(2) << month << '.' << std::setw(4) << year;
    return out.str();
  }

  static int getCreated() {
    return created;
  }

  friend std::ostream& operator<<(std::ostream& out, const Date3& date) {
    return out << date.info();
  }

  bool save(const std::string& path) const {
    std::ofstream out(path);
    out << day << ' ' << month << ' ' << year << '\n';
    out.close();
    return static_cast<bool>(out);
  }

  bool load(const std::string& path) {
    std::ifstream in(path);
    int d, m, y;
    // Обновляем объект только после успешного чтения и проверки даты.
    return (in >> d >> m >> y) && setDate(d, m, y);
  }
};

int main() {
  Date3 standard;
  Date3 dates[]{Date3(5, 5, 2026), Date3(31, 1, 2024), Date3(31, 12, 2026)};
  Date3 copy(dates[0]);

  std::cout << "Дата по умолчанию: " << standard << '\n';
  std::cout << "Копия: " << copy << '\n';
  standard.setDay(12);
  standard.setMonth(3);
  standard.setYear(2026);
  std::cout << "После сеттеров: " << standard.getDay() << ' '
       << standard.getMonth() << ' ' << standard.getYear() << '\n';

  for (auto& date : dates) {
    std::cout << date << ", день равен месяцу: "
         << (date.dayEqualsMonth() ? "да" : "нет");
    date.addMonth();
    std::cout << ", через месяц: " << date << '\n';
  }

  int d, m, y;
  std::cout << "Введите день, месяц и год: ";
  if (!(std::cin >> d >> m >> y)) {
    return 1;
  }
  Date3 entered;
  if (!entered.setDate(d, m, y)) {
    std::cerr << "Некорректная дата\n";
    return 1;
  }

  std::cout << "Введённая дата: " << entered << ", день равен месяцу: "
       << (entered.dayEqualsMonth() ? "да" : "нет") << '\n';
  if (entered.addMonth()) {
    std::cout << "Через месяц: " << entered << '\n';
  } else {
    std::cout << "Следующий месяц вне диапазона дат\n";
  }

  Date3 fromFile;
  if (!entered.save("date.txt") || !fromFile.load("date.txt")) {
    std::cerr << "Ошибка работы с date.txt\n";
    return 1;
  }
  std::cout << "Дата из файла: " << fromFile << '\n';
  std::cout << "Всего создано объектов: " << Date3::getCreated() << '\n';
}
