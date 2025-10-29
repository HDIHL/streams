#include <iostream>
#include <fstream>
#include <ctime>

using namespace std;

class Matrix {
private:
    int rows;
    int cols;
    int** data;

public:
    Matrix() : rows(0), cols(0), data(nullptr) {}

    ~Matrix() {
        Free();
    }

    void Allocate() {
        data = new int* [rows];
        for (int i = 0; i < rows; i++)
            data[i] = new int[cols];
    }

    void Free() {
        if (data) {
            for (int i = 0; i < rows; i++)
                delete[] data[i];
            delete[] data;
            data = nullptr;
        }
    }

    void FillRandom() {
        srand((unsigned)time(0));
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = rand() % 10;
    }

 
    friend istream& operator>>(istream& in, Matrix& m) {
        m.Free();

        string label;

        if (in.peek() == 'c') {
            in >> label >> m.cols >> label >> m.rows;
            m.Allocate();
            for (int i = 0; i < m.rows; i++)
                for (int j = 0; j < m.cols; j++)
                    in >> m.data[i][j];
        }
        else {
            cout << "enter rows: ";
            in >> m.rows;
            cout << "enter cols: ";
            in >> m.cols;
            m.Allocate();
            m.FillRandom();
        }

        return in;
    }

    friend ostream& operator<<(ostream& out, const Matrix& m) {
        out << "cols: " << m.cols << " rows: " << m.rows << endl;
        for (int i = 0; i < m.rows; i++) {
            for (int j = 0; j < m.cols; j++)
                out << m.data[i][j] << " ";
            out << endl;
        }
        return out;
    }
};

int main() {
    Matrix A;

    cin >> A;

    cout << "\nMatrix A:\n" << A;

    ofstream fout("matrix.txt");
    fout << A;
    fout.close();


    Matrix B;
    ifstream fin("matrix.txt");
    fin >> B;
    fin.close();

    cout << "\nMatrix B (loaded from file):\n" << B;

    return 0;
}

