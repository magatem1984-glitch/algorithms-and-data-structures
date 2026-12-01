#include <iostream>
#include <vector>

bool isPrime(int x) {
    if (x < 2) {
        return false;
    }
    for (int d = 2; d <= x / d; ++d) {
        if (x % d == 0) {
            return false;
        }
    }
    return true;
}

void print(const std::vector<int>& v) {
    std::cout << '[';
    for (auto it = v.begin(); it != v.end(); ++it) {
        if (it != v.begin()) {
            std::cout << ' ';
        }
        std::cout << *it;
    }
    std::cout << "]\n";
}

int main() {
    int n;
    std::cout << "Введите размер вектора: ";
    if (!(std::cin >> n) || n < 0) {
        return 1;
    }

    std::vector<int> v(n), primes;
    std::cout << "Введите элементы: ";
    for (int& x : v) {
        std::cin >> x;
    }
    if (!std::cin) {
        return 1;
    }

    for (int x : v) {
        if (isPrime(x)) {
            primes.push_back(x);
        }
    }

    std::cout << "Исходный вектор: ";
    print(v);
    std::cout << "Простые числа: ";
    print(primes);
    std::cout << "Количество: " << primes.size() << '\n';
}
