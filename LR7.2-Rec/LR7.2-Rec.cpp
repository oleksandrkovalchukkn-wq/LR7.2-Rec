#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void Print(int** a, const int rowCount, const int colCount, int i = 0, int j = 0);
void Change(int** a, const int rowCount, const int colCount, int j = 1);
int FindMaxRow(int** a, const int rowCount, int colIndex, int i = 0, int maxRowIdx = 0);
int FindMinRow(int** a, const int rowCount, int colIndex, int i = 0, int minRowIdx = 0);

int main()
{
    srand((unsigned)time(NULL));

    int Low = -10;
    int High = 30;

    int k, n; // рядки та стовпці

    cout << "rows = "; cin >> k;
    cout << "cols = "; cin >> n;

    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    Create(a, k, n, Low, High);

    Print(a, k, n);

    Change(a, k, n);

    cout << "Modified:" << endl;
    Print(a, k, n);

    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void Create(int** a, const int k, const int n, const int Low, const int High, int i, int j)
{
    if (i >= k) return;

    a[i][j] = Low + rand() % (High - Low + 1);

    if (j < n - 1)
        Create(a, k, n, Low, High, i, j + 1);
    else
        Create(a, k, n, Low, High, i + 1, 0);
}

void Print(int** a, const int k, const int n, int i, int j)
{
    if (i >= k)
    {
        cout << endl;
        return;
    }

    if (j == 0 && i == 0) cout << endl;

    cout << setw(5) << a[i][j];

    if (j < n - 1)
    {
        Print(a, k, n, i, j + 1);
    }
    else
    {
        cout << endl;
        Print(a, k, n, i + 1, 0);
    }
}

int FindMaxRow(int** a, const int rowCount, int colIndex, int i, int maxRowIdx)
{
    if (i >= rowCount) return maxRowIdx;

    if (a[i][colIndex] > a[maxRowIdx][colIndex])
        maxRowIdx = i;

    return FindMaxRow(a, rowCount, colIndex, i + 1, maxRowIdx);
}

int FindMinRow(int** a, const int rowCount, int colIndex, int i, int minRowIdx)
{
    if (i >= rowCount) return minRowIdx;

    if (a[i][colIndex] < a[minRowIdx][colIndex])
        minRowIdx = i;

    return FindMinRow(a, rowCount, colIndex, i + 1, minRowIdx);
}

void Change(int** a, const int k, const int n, int j)
{
    if (j >= n) return; 

    int maxRowIndex = FindMaxRow(a, k, j - 1);
    int minRowIndex = FindMinRow(a, k, j);

    int temp = a[maxRowIndex][j - 1];
    a[maxRowIndex][j - 1] = a[minRowIndex][j];
    a[minRowIndex][j] = temp;

    Change(a, k, n, j + 2);
}