#include <fstream>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;

struct MatrixPair {
    Matrix a;
    Matrix b;
};

Matrix readMatrix(std::istream& in, int rows, int cols) {
    Matrix matrix(rows, std::vector<long long>(cols));
    for (auto& row : matrix) {
        for (auto& value : row) {
            in >> value;
        }
    }
    return matrix;
}

Matrix multiply(const MatrixPair& pair, int m, int n, int l) {
    Matrix result(m, std::vector<long long>(l));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < l; ++j) {
            for (int p = 0; p < n; ++p) {
                result[i][j] += pair.a[i][p] * pair.b[p][j];
            }
        }
    }
    return result;
}

void writeMatrix(std::ostream& out, const Matrix& matrix) {
    for (const auto& row : matrix) {
        for (std::size_t j = 0; j < row.size(); ++j) {
            out << row[j] << (j + 1 == row.size() ? '\n' : ' ');
        }
    }
}

void printFile(const char* name) {
    std::ifstream in(name);
    std::cout << name << ":\n" << in.rdbuf() << '\n';
}

int main() {
    std::ifstream in("input.txt");
    int k, m, n, l;
    if (!(in >> k >> m >> n >> l) || k < 0 || m <= 0 || n <= 0 || l <= 0) {
        std::cerr << "Некорректный заголовок input.txt\n";
        return 1;
    }

    std::vector<Matrix> products;
    for (int t = 0; t < k; ++t) {
        MatrixPair pair{readMatrix(in, m, n), readMatrix(in, n, l)};
        if (!in) {
            std::cerr << "Ошибка чтения матриц\n";
            return 1;
        }
        products.push_back(multiply(pair, m, n, l));
    }
    in.close();

    std::ofstream out("output.txt");
    out << k << ' ' << m << ' ' << l << '\n';
    for (const auto& product : products) {
        out << '\n';
        writeMatrix(out, product);
    }
    out.close();
    if (!out) {
        std::cerr << "Ошибка записи output.txt\n";
        return 1;
    }

    printFile("input.txt");
    printFile("output.txt");
}
