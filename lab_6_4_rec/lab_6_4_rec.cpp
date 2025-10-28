#include <iostream>
#include <cmath>
#include <ctime>
using namespace std;

void Create_A_Rec(double* a, int i, const int size) {
    if (i == size) return;
    a[i] = (rand() % 201 - 100) / 10.0;
    Create_A_Rec(a, i + 1, size);
}

void Print_A_Rec(double* a, int i, const int size) {
    if (i == 0) cout << "Array = [ ";
    if (i == size) { cout << "]" << endl; return; }
    cout << a[i] << " ";
    Print_A_Rec(a, i + 1, size);
}

int Min_Rec(double* a, int i, const int size, int minIndex) {
    if (i == size) return minIndex;
    if (a[i] < a[minIndex]) minIndex = i;
    return Min_Rec(a, i + 1, size, minIndex);
}

void Find_Points_Rec(double* a, int i, const int size, int& p1, int& p2) {
    if (i == size || (p1 != -1 && p2 != -1)) return;
    if (a[i] < 0) {
        if (p1 == -1) p1 = i;
        else if (p2 == -1) p2 = i;
    }
    Find_Points_Rec(a, i + 1, size, p1, p2);
}

double Sum_Between_Rec(double* a, int i, int p2) {
    if (i >= p2) return 0;
    return a[i] + Sum_Between_Rec(a, i + 1, p2);
}

void Copy_Small_Rec(double* a, double* temp, int i, int size, int& k) {
    if (i == size) return;
    if (fabs(a[i]) <= 1) temp[k++] = a[i];
    Copy_Small_Rec(a, temp, i + 1, size, k);
}

void Copy_Big_Rec(double* a, double* temp, int i, int size, int& k) {
    if (i == size) return;
    if (fabs(a[i]) > 1) temp[k++] = a[i];
    Copy_Big_Rec(a, temp, i + 1, size, k);
}

int main() {
    srand((unsigned)time(0));

    int n;
    cout << "n = ";
    cin >> n;

    double* a = new double[n];

    Create_A_Rec(a, 0, n);
    Print_A_Rec(a, 0, n);

    int minIndex = Min_Rec(a, 0, n, 0);
    cout << "Min element: " << a[minIndex] << " (index " << minIndex << ")" << endl;

    int p1 = -1, p2 = -1;
    Find_Points_Rec(a, 0, n, p1, p2);
    if (p1 != -1 && p2 != -1 && p1 < p2) {
        double sum = Sum_Between_Rec(a, p1 + 1, p2);
        cout << "First negative index = " << p1 << endl;
        cout << "Second negative index = " << p2 << endl;
        cout << "Sum between them = " << sum << endl;
    }
    else {
        cout << "Not enough negative elements to calculate the sum." << endl;
    }

    double* temp = new double[n];
    int k = 0;
    Copy_Small_Rec(a, temp, 0, n, k);
    Copy_Big_Rec(a, temp, 0, n, k);
    for (int i = 0; i < n; i++) a[i] = temp[i];
    delete[] temp;

    cout << "After rearranging (|a[i]| <= 1 first):" << endl;
    Print_A_Rec(a, 0, n);

    delete[] a;
    return 0;
}
