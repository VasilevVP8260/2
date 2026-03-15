#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <limits>
#include <string>
#include <sstream>

using namespace std;

// Функция для безопасного ввода целого числа (размеры матрицы)
bool getValidInteger(int& num) {
    string input;
    getline(cin, input);

    // Удаляем пробелы
    size_t start = input.find_first_not_of(" \t\n\r");
    if (start == string::npos) {
        return false;
    }

    size_t end = input.find_last_not_of(" \t\n\r");
    string trimmed = input.substr(start, end - start + 1);

    // Проверка, что все символы - цифры (без минуса, так как размеры > 0)
    for (char c : trimmed) {
        if (!isdigit(c)) {
            return false;
        }
    }

    // Преобразование в число
    try {
        size_t pos;
        long long val = stoll(trimmed, &pos);

        if (pos != trimmed.length()) {
            return false;
        }

        if (val <= 0 || val > numeric_limits<int>::max()) {
            return false;
        }

        num = static_cast<int>(val);
        return true;
    }
    catch (...) {
        return false;
    }
}

// Функция для ввода вещественного числа (для элементов матрицы)
bool getSimpleDouble(double& num) {
    cin >> num;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    // Проверка на отрицательное число
    if (num < 0) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

// Функция для форматированного вывода чисел

// Преобразует число в строку с удалением лишних нулей после точки
string formatNumber(double value) {
    // Проверяем, является ли число целым
    double intpart;
    if (modf(value, &intpart) == 0.0) {
        // Это целое число - выводим без точки
        return to_string(static_cast<int>(value));
    }

    // Контроль формата для дробных чисел 
    stringstream ss;
    ss << value;

    return ss.str();
}

// Класс для работы с матрицами
class Matrix {
private:
    vector<vector<double>> data;
    int rows, cols;

public:
    // Конструкторы

    // Конструктор с заданными размерами
    Matrix(int m, int n) : rows(m), cols(n) {
        data.resize(m, vector<double>(n, 0.0));
    }

    // Конструктор копирования
    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
        data = other.data;
    }

    // Ввод матрицы с клавиатуры
    void input(const string& name) {
        cout << "\nВвод матрицы " << name << " размером " << rows << "x" << cols << ":\n";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << "Элемент [" << i << "][" << j << "]: ";

                double val;
                while (!getSimpleDouble(val)) {
                    cout << "Ошибка! Введите число >= 0: ";
                }

                data[i][j] = val;
            }
        }
    }

     // Вывод матрицы на экран с форматированием
    void print(const string& name) const {
        cout << name << ":\n";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << setw(12) << formatNumber(data[i][j]) << " ";
            }
            cout << endl;
        }
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    double getElement(int i, int j) const {
        return data[i][j];
    }

    void setElement(int i, int j, double val) {
        data[i][j] = val;
    }

    // 1. Вычисление ранга матрицы (метод гаусса)
    // Вычисление ранга матрицы методом Гаусса
    int rank() const {
        if (rows == 0 || cols == 0) return 0;

        // Создаём копию матрицы для преобразований
        Matrix temp = *this;
        int rank = 0;
        vector<bool> rowUsed(rows, false);

        const double EPS = 1e-10;

        for (int col = 0; col < cols && rank < rows; col++) {
            // Поиск опорного элемента
            int pivotRow = -1;
            for (int i = 0; i < rows; i++) {
                if (!rowUsed[i] && fabs(temp.data[i][col]) > EPS) {
                    pivotRow = i;
                    break;
                }
            }

            if (pivotRow == -1) continue;

            // Опорный элемент
            rowUsed[pivotRow] = true;
            rank++;

            // Нормализация опорной строки
            double pivot = temp.data[pivotRow][col];
            for (int j = col; j < cols; j++) {
                temp.data[pivotRow][j] /= pivot;
            }

            // Исключение текущего столбца из других строк
            for (int i = 0; i < rows; i++) {
                if (i != pivotRow && fabs(temp.data[i][col]) > EPS) {
                    double factor = temp.data[i][col];
                    for (int j = col; j < cols; j++) {
                        temp.data[i][j] -= factor * temp.data[pivotRow][j];
                    }
                }
            }
        }

        return rank;
    }

    // 2. Транспонирование матрицы
    Matrix transpose() const {
        Matrix result(cols, rows);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result.setElement(j, i, data[i][j]);
            }
        }

        return result;
    }

    // 3. Проверка на квадратную матрицу
    // Проверка, является ли матрица квадратной
    bool isSquare() const {
        return rows == cols;
    }

    // Вычисление определителя методом Лапласа
    double determinant() const {
        if (!isSquare()) {
            throw runtime_error("Определитель можно вычислить только для квадратной матрицы");
        }

        int n = rows;

        // Базовые случаи
        if (n == 1) return data[0][0];

        if (n == 2) {
            return data[0][0] * data[1][1] - data[0][1] * data[1][0];
        }

        // Разложение Лапласа по первой строке
        double det = 0;
        int sign = 1;

        for (int i = 0; i < n; i++) {
            // Создаём минор (матрица без первой строки и i-го столбца)
            Matrix minor(n - 1, n - 1);

            for (int r = 1; r < n; r++) {
                int minorCol = 0;
                for (int c = 0; c < n; c++) {
                    if (c == i) continue;
                    minor.setElement(r - 1, minorCol++, data[r][c]);
                }
            }

            det += sign * data[0][i] * minor.determinant();
            sign = -sign;
        }

        return det;
    }

    // Вычисление следа матрицы
    double trace() const {
        if (!isSquare()) {
            throw runtime_error("След можно вычислить только для квадратной матрицы");
        }

        double tr = 0;
        for (int i = 0; i < rows; i++) {
            tr += data[i][i];
        }

        return tr;
    }

    // Вычисление обратной матрицы методом присоединённой матрицы
    Matrix inverse() const {
        if (!isSquare()) {
            throw runtime_error("Обратную матрицу можно вычислить только для квадратной матрицы");
        }

        double det = determinant();
        const double EPS = 1e-10;

        if (fabs(det) < EPS) {
            throw runtime_error("Матрица вырождена (определитель = 0)");
        }

        int n = rows;
        Matrix result(n, n);

        // Случай 1x1
        if (n == 1) {
            result.setElement(0, 0, 1.0 / data[0][0]);
            return result;
        }

        // Случай 2x2
        if (n == 2) {
            double a = data[0][0], b = data[0][1];
            double c = data[1][0], d = data[1][1];

            result.setElement(0, 0, d / det);
            result.setElement(0, 1, -b / det);
            result.setElement(1, 0, -c / det);
            result.setElement(1, 1, a / det);

            return result;
        }

        // Для больших матриц
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Создаём минор
                Matrix minor(n - 1, n - 1);

                int minorRow = 0;
                for (int r = 0; r < n; r++) {
                    if (r == i) continue;

                    int minorCol = 0;
                    for (int c = 0; c < n; c++) {
                        if (c == j) continue;

                        minor.setElement(minorRow, minorCol++, data[r][c]);
                    }
                    minorRow++;
                }

                double minorDet = minor.determinant();
                double cofactor = ((i + j) % 2 == 0 ? 1 : -1) * minorDet;

                // Транспонирование при сохранении
                result.setElement(j, i, cofactor / det);
            }
        }

        return result;
    }

    // 4. Операции с матрицами
    // Оператор проверки на равенство
    bool operator==(const Matrix& other) const {
        if (rows != other.rows || cols != other.cols) {
            return false;
        }

        const double EPS = 1e-10;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (fabs(data[i][j] - other.data[i][j]) > EPS) {
                    return false;
                }
            }
        }

        return true;
    }

    // Оператор сложения матриц
    Matrix operator+(const Matrix& other) const {
        if (rows != other.rows || cols != other.cols) {
            throw runtime_error("Сложение невозможно: матрицы разного размера");
        }

        Matrix result(rows, cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result.setElement(i, j, data[i][j] + other.data[i][j]);
            }
        }

        return result;
    }

    // Оператор умножения матриц
    Matrix operator*(const Matrix& other) const {
        if (cols != other.rows) {
            throw runtime_error("Умножение невозможно: число столбцов первой матрицы не равно числу строк второй");
        }

        Matrix result(rows, other.cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < other.cols; j++) {
                double sum = 0;
                for (int k = 0; k < cols; k++) {
                    sum += data[i][k] * other.data[k][j];
                }
                result.setElement(i, j, sum);
            }
        }

        return result;
    }
};

// Функции для ввода размеров матриц
// Ввод размеров матрицы с проверкой корректности
void inputDimensions(int& m, int& n, const string& matrixName) {
    cout << "\nВведите размеры матрицы " << matrixName << " (M x N):\n";

    cout << "M (количество строк): ";
    while (!getValidInteger(m)) {
        cout << "Ошибка! Введите положительное целое число: ";
    }

    cout << "N (количество столбцов): ";
    while (!getValidInteger(n)) {
        cout << "Ошибка! Введите положительное целое число: ";
    }
}

// Главная функция
int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ПРОГРАММА ДЛЯ РАБОТЫ С МАТРИЦАМИ\n";

    try {
        // Ввод размеров и элементов первой матрицы
        int m1, n1;
        inputDimensions(m1, n1, "A");
        Matrix A(m1, n1);
        A.input("A");

        // Ввод размеров и элементов второй матрицы
        int m2, n2;
        inputDimensions(m2, n2, "B");
        Matrix B(m2, n2);
        B.input("B");

        // Вывод исходных матриц
        cout << "\nИсходные матрицы:\n";
        A.print("Матрица A");
        cout << endl;
        B.print("Матрица B");

        // 1. Ранги матриц
        cout << "\n1. Ранги матриц\n";

        int rankA = A.rank();
        int rankB = B.rank();
        cout << "Ранг матрицы A: " << rankA << endl;
        cout << "Ранг матрицы B: " << rankB << endl;

        // 2. Транспонирование 
        cout << "\n2. Транспонирование\n";

        Matrix AT = A.transpose();
        Matrix BT = B.transpose();
        AT.print("Транспонированная A^T");
        cout << endl;
        BT.print("Транспонированная B^T");

        // 3. Квадратные матрицы
        cout << "\n3. Квадратные матрицы";

        // Обработка матрицы A
        if (A.isSquare()) {
            cout << "\nМатрица A является квадратной (" << m1 << "x" << n1 << ")\n";

            double detA = A.determinant();
            cout << "   Определитель матрицы A: " << formatNumber(detA) << endl;

            double traceA = A.trace();
            cout << "   След матрицы A: " << formatNumber(traceA) << endl;

            const double EPS = 1e-10;
            if (fabs(detA) > EPS) {
                Matrix invA = A.inverse();
                invA.print("   Обратная матрица A^(-1)");
            }
            else {
                cout << "   Обратная матрица не существует (определитель = 0)\n";
            }
        }
        else {
            cout << "\nМатрица A не является квадратной (" << m1 << "x" << n1 << ")\n";
        }

        // Обработка матрицы B
        if (B.isSquare()) {
            cout << "\nМатрица B является квадратной (" << m2 << "x" << n2 << ")\n";

            double detB = B.determinant();
            cout << "   Определитель матрицы B: " << formatNumber(detB) << endl;

            double traceB = B.trace();
            cout << "   След матрицы B: " << formatNumber(traceB) << endl;

            const double EPS = 1e-10;
            if (fabs(detB) > EPS) {
                Matrix invB = B.inverse();
                invB.print("   Обратная матрица B^(-1)");
            }
            else {
                cout << "   Обратная матрица не существует (определитель = 0)\n";
            }
        }
        else {
            cout << "\nМатрица B не является квадратной (" << m2 << "x" << n2 << ")\n";
        }

        // 4. Операции с матрицами
        cout << "\n4. Операции с матрицами";

        // Проверка на равенство
        cout << "\n4.1. Проверка на равенство:\n";
        if (A == B) {
            cout << "   Матрицы A и B равны\n";
        }
        else {
            cout << "   Матрицы A и B не равны\n";
        }

        // Сложение матриц
        cout << "\n4.2. Сложение матриц A + B:\n";
        if (m1 == m2 && n1 == n2) {
            try {
                Matrix C = A + B;
                C.print("   Результат сложения A + B");
            }
            catch (const exception& e) {
                cout << "   Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "   Сложение невозможно: матрицы разного размера\n";
            cout << "   A: " << m1 << "x" << n1 << ", B: " << m2 << "x" << n2 << "\n";
        }

        // Умножение матриц (A * B)
        cout << "\n4.3. Умножение матриц A * B:\n";
        if (n1 == m2) {
            try {
                Matrix C = A * B;
                C.print("   Результат умножения A * B");
            }
            catch (const exception& e) {
                cout << "   Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "   Умножение A * B невозможно: число столбцов A (" << n1
                << ") != число строк B (" << m2 << ")\n";
        }

        // Умножение матриц (B * A)
        cout << "\n4.4. Умножение матриц B * A:\n";
        if (n2 == m1) {
            try {
                Matrix C = B * A;
                C.print("   Результат умножения B * A");
            }
            catch (const exception& e) {
                cout << "   Ошибка: " << e.what() << endl;
            }
        }
        else {
            cout << "   Умножение B * A невозможно: число столбцов B (" << n2
                << ") != число строк A (" << m1 << ")\n";
        }

    }
    catch (const exception& e) {
        cerr << "\n" << string(60, '=') << "\n";
        cerr << "ОШИБКА: " << e.what() << endl;
        cerr << string(60, '=') << "\n";
        return 1;
    }

    cout << "\nПрограмма завершена.\n";

    return 0;
}