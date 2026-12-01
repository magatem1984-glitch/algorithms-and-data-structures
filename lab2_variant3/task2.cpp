#include <iostream>
#include <optional>
#include <unordered_map>
#include <vector>

std::vector<int> concat(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> result;
    result.reserve(a.size() + b.size());
    result.insert(result.end(), a.begin(), a.end());
    result.insert(result.end(), b.begin(), b.end());
    return result;
}

std::optional<long long> findDivisor(const std::vector<int>& v) {
    std::optional<long long> maximum;
    for (long long x : v) {
        long long magnitude = x < 0 ? -x : x;
        if (magnitude % 256 == 15 && (!maximum || x > *maximum)) {
            maximum = x;
        }
    }
    return maximum;
}

long long countPairs(const std::vector<int>& v, long long mod) {
    std::unordered_map<long long, long long> seen[2];
    long long count = 0;
    for (long long x : v) {
        int group = (x % 7 == 0);
        long long r = (x % mod + mod) % mod;
        long long r2 = (mod - r) % mod;
        auto it = seen[1 - group].find(r2);
        if (it != seen[1 - group].end()) {
            count += it->second;
        }
        ++seen[group][r];
    }
    return count;
}

bool readVector(std::vector<int>& v, const char* name) {
    int n;
    std::cout << "Введите размер " << name << ": ";
    if (!(std::cin >> n) || n < 0) {
        return false;
    }

    v.resize(n);
    std::cout << "Введите элементы " << name << ": ";
    for (int& x : v) {
        std::cin >> x;
    }
    return static_cast<bool>(std::cin);
}

int main() {
    std::vector<int> a, b;
    if (!readVector(a, "A") || !readVector(b, "B")) {
        return 1;
    }

    auto v = concat(a, b);
    std::cout << "Сцепление:";
    for (int x : v) {
        std::cout << ' ' << x;
    }
    std::cout << '\n';

    auto divisor = findDivisor(v);
    if (!divisor) {
        std::cout << "В последовательности нет числа с окончанием 0F.\n";
        return 0;
    }

    std::cout << "Максимальный элемент с окончанием 0F: " << *divisor << '\n';
    long long mod = *divisor < 0 ? -*divisor : *divisor;
    std::cout << "Количество пар: " << countPairs(v, mod) << '\n';
}
