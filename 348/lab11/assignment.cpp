// MatrixOperations.cpp
// Compile: g++ -std=c++17 -O2 -Wall -Wextra MatrixOperations.cpp -o MatrixOperations

#include <bits/stdc++.h>
using namespace std;

class Matrix {
private:
    size_t n;
    vector<vector<int>> a;

public:
    // constructors
    Matrix() : n(0) {}
    Matrix(size_t n_) : n(n_), a(n_, vector<int>(n_, 0)) {}

    size_t size() const { return n; }

    // access
    int at(size_t r, size_t c) const { return a.at(r).at(c); }
    int& at(size_t r, size_t c) { return a.at(r).at(c); }

    // read N and two N x N matrices from file
    // returns pair<Matrix,Matrix>
    static pair<Matrix, Matrix> readTwoFromFile(const string& filename) {
        ifstream fin(filename);
        if (!fin) throw runtime_error("Cannot open file: " + filename);

        size_t N;
        fin >> N;
        Matrix m1(N), m2(N);
        for (size_t i = 0; i < N; ++i)
            for (size_t j = 0; j < N; ++j)
                fin >> m1.a[i][j];
        for (size_t i = 0; i < N; ++i)
            for (size_t j = 0; j < N; ++j)
                fin >> m2.a[i][j];
        return {m1, m2};
    }

    // print with aligned columns
    void print(const string& title = "") const {
        if (!title.empty()) cout << title << '\n';
        // compute width by largest absolute value
        int width = 1;
        for (size_t i = 0; i < n; ++i)
            for (size_t j = 0; j < n; ++j) {
                int len = to_string(a[i][j]).length();
                if (len > width) width = len;
            }
        width += 1; // spacing

        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j)
                cout << setw(width) << a[i][j];
            cout << '\n';
        }
    }

    // operator + (matrix addition)
    Matrix operator+(const Matrix& other) const {
        if (n != other.n) throw runtime_error("Addition: size mismatch");
        Matrix res(n);
        for (size_t i = 0; i < n; ++i)
            for (size_t j = 0; j < n; ++j)
                res.a[i][j] = a[i][j] + other.a[i][j];
        return res;
    }

    // operator * (matrix multiplication)
    Matrix operator*(const Matrix& other) const {
        if (n != other.n) throw runtime_error("Multiplication: size mismatch");
        Matrix res(n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t k = 0; k < n; ++k) {
                int aik = a[i][k];
                for (size_t j = 0; j < n; ++j) {
                    res.a[i][j] += aik * other.a[k][j];
                }
            }
        }
        return res;
    }

    // sum of main and secondary diagonals
    // if n is odd, center element counted twice? Problem statement ambiguous.
    // We'll sum both diagonals and if center counted twice subtract once.
    long long sumDiagonals() const {
        long long sum = 0;
        for (size_t i = 0; i < n; ++i) {
            sum += a[i][i];                 // main
            sum += a[i][n - 1 - i];        // secondary
        }
        if (n % 2 == 1) {
            sum -= a[n / 2][n / 2]; // center counted twice
        }
        return sum;
    }

    // swap rows (return a new matrix, original not modified if passed by value)
    static Matrix swapRows(Matrix m, size_t r1 = 0, size_t r2 = 1) {
        if (r1 >= m.n || r2 >= m.n) throw runtime_error("swapRows: index out of bounds");
        swap(m.a[r1], m.a[r2]);
        return m;
    }

    // swap columns (return a new matrix)
    static Matrix swapCols(Matrix m, size_t c1 = 0, size_t c2 = 1) {
        if (c1 >= m.n || c2 >= m.n) throw runtime_error("swapCols: index out of bounds");
        for (size_t i = 0; i < m.n; ++i)
            swap(m.a[i][c1], m.a[i][c2]);
        return m;
    }

    // update element (in-place)
    // default row=0, col=0, value=100
    void updateElement(size_t row = 0, size_t col = 0, int value = 100) {
        if (row >= n || col >= n) throw runtime_error("updateElement: index out of bounds");
        a[row][col] = value;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    try {
        string filename;
        cout << "Enter file name: ";
        if (!(cin >> filename)) {
            cerr << "No filename provided\n";
            return 1;
        }

        auto [A, B] = Matrix::readTwoFromFile(filename);

        cout << "\nMatrix A:\n";
        A.print();
        cout << "\nMatrix B:\n";
        B.print();

        // 2. Add the two matrices
        Matrix sum = A + B;
        cout << "\nA + B =\n";
        sum.print();

        // 3. Multiply two matrices
        Matrix prod = A * B;
        cout << "\nA * B =\n";
        prod.print();

        // 4. Sum of diagonals (for A, and for B)
        cout << "\nSum of diagonals of A: " << A.sumDiagonals() << '\n';
        cout << "Sum of diagonals of B: " << B.sumDiagonals() << '\n';

        // 5. Swap rows (function should take matrix by value so original not modified)
        // default swap rows 0 and 1
        Matrix A_swapped_rows = Matrix::swapRows(A, 0, 1);
        cout << "\nA with rows 0 and 1 swapped (original A unchanged):\n";
        A_swapped_rows.print();

        // 6. Swap columns (default 0 and 1)
        Matrix B_swapped_cols = Matrix::swapCols(B, 0, 1);
        cout << "\nB with columns 0 and 1 swapped (original B unchanged):\n";
        B_swapped_cols.print();

        // 7. Update an element (default row=0,col=0,value=100)
        Matrix A_updated = A; // copy
        A_updated.updateElement(0, 0, 100);
        cout << "\nA after updating element (0,0) -> 100:\n";
        A_updated.print();

        // Demonstrate ability to use other indices/values
        if (A.size() >= 2) {
            Matrix A_up2 = A;
            A_up2.updateElement(1, 1, 999);
            cout << "\nA after updating element (1,1) -> 999:\n";
            A_up2.print();
        }

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 2;
    }

    return 0;
}

