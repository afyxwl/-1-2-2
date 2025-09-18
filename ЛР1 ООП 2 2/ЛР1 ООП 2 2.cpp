#include <iostream>
#include <Windows.h>
#include <algorithm>   
#include <io.h>
#include <fcntl.h>
using namespace std;

class DoubleArray {
private:
    double** arr;  
    int n, m;      

public:
 
    DoubleArray() {
        n = 0;
        m = 0;
        arr = nullptr;
    }

    DoubleArray(int rows, int cols) {
        n = rows;
        m = cols;
        arr = new double* [n];
        for (int i = 0; i < n; i++) {
            arr[i] = new double[m];
            for (int j = 0; j < m; j++) {
                arr[i][j] = 0.0;
            }
        }
    }

    ~DoubleArray() {
        if (arr) {
            for (int i = 0; i < n; i++) {
                delete[] arr[i];
            }
            delete[] arr;
        }
    }

    void Input() {
        wcout << L"Введіть елементи масиву " << n << L"x" << m << L":\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                wcout << L"arr[" << i << L"][" << j << L"] = ";
                wcin >> arr[i][j];
            }
        }
    }

    void Print() {
        wcout << L"Масив:\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                wcout << arr[i][j] << L"\t";
            }
            wcout << endl;
        }
    }

    void SortRowsDesc() {
        for (int i = 0; i < n; i++) {
            sort(arr[i], arr[i] + m, greater<double>());
        }
    }

    int getCount() {
        return n * m;
    }

    void setAddScalar(double x) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                arr[i][j] += x;
            }
        }
    }
};

int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    _setmode(_fileno(stdout), _O_U8TEXT);
    _setmode(_fileno(stdin), _O_U8TEXT);

    int n, m;
    wcout << L"Введіть кількість рядків: ";
    wcin >> n;
    wcout << L"Введіть кількість стовпців: ";
    wcin >> m;
    
    DoubleArray A(n, m);

    A.Input();
    wcout << L"\nПочатковий масив:\n";
    A.Print();

    wcout << L"\nКількість елементів у масиві = " << A.getCount() << endl;

    double scalar;
    wcout << L"\nВведіть скаляр для додавання: ";
    wcin >> scalar;
    A.setAddScalar(scalar);

    wcout << L"\nМасив після додавання скаляра:\n";
    A.Print();

    A.SortRowsDesc();
    wcout << L"\nМасив після сортування рядків по спаданню:\n";
    A.Print();

    system("pause");
    return 0;
}
