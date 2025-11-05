#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void Input(int** a, const int rowCount, const int colCount, int i = 0, int j = 0);
void Print(int** a, const int rowCount, const int colCount, int i = 0, int j = 0);
bool CountColWithoutZero(int** a, const int rowCount, const int colCount, int& count, int j = 0);
bool ColHasZero(int** a, const int rowCount, int j, int i = 0);
int RowCharacteristic(int* row, const int colCount, int j = 0);
void SortRows(int** a, const int rowCount, const int colCount, int i = 0, int j = 1);

int main()
{
    srand((unsigned)time(NULL));
    int Low = -15;
    int High = 15;
    int rowCount, colCount;

    cout << "rowCount = ";
    cin >> rowCount;
    cout << "colCount = ";
    cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Input(a, rowCount, colCount);

    cout << "\nInitial matrix:" << endl;
    Print(a, rowCount, colCount);

    int count = 0;
    if (CountColWithoutZero(a, rowCount, colCount, count))
        cout << "Number of columns without zeros = " << count << endl;
    else
        cout << "All columns have at least one zero" << endl;

    SortRows(a, rowCount, colCount);

    cout << "\nMatrix after sorting:" << endl;
    Print(a, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}


void Create(int** a, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
    if (i == rowCount) return;
    a[i][j] = Low + rand() % (High - Low + 1);
    if (j + 1 < colCount) Create(a, rowCount, colCount, Low, High, i, j + 1);
    else Create(a, rowCount, colCount, Low, High, i + 1, 0);
}


void Input(int** a, const int rowCount, const int colCount, int i, int j)
{
    if (i == rowCount) return;
    cout << "a[" << i << "][" << j << "] = ";
    cin >> a[i][j];
    if (j + 1 < colCount) Input(a, rowCount, colCount, i, j + 1);
    else Input(a, rowCount, colCount, i + 1, 0);
}


void Print(int** a, const int rowCount, const int colCount, int i, int j)
{
    if (i == rowCount) return;
    cout << setw(4) << a[i][j];
    if (j + 1 < colCount)
        Print(a, rowCount, colCount, i, j + 1);
    else
    {
        cout << endl;
        Print(a, rowCount, colCount, i + 1, 0);
    }
}

// перевірка чи колонка має нуль
bool ColHasZero(int** a, const int rowCount, int j, int i)
{
    if (i == rowCount) return false;
    if (a[i][j] == 0) return true;
    return ColHasZero(a, rowCount, j, i + 1);
}

// підрахунок колонок без нулів (рекурсія)
bool CountColWithoutZero(int** a, const int rowCount, const int colCount, int& count, int j)
{
    if (j == colCount) return count > 0;
    if (!ColHasZero(a, rowCount, j)) count++;
    return CountColWithoutZero(a, rowCount, colCount, count, j + 1);
}

// характеристика рядка – сума парних додатних
int RowCharacteristic(int* row, const int colCount, int j)
{
    if (j == colCount) return 0;
    int add = (row[j] > 0 && row[j] % 2 == 0) ? row[j] : 0;
    return add + RowCharacteristic(row, colCount, j + 1);
}

// сортування рядків за зростанням характеристики
void SortRows(int** a, const int rowCount, const int colCount, int i, int j)
{
    if (i >= rowCount - 1) return;
    if (j >= rowCount)
    {
        SortRows(a, rowCount, colCount, i + 1, i + 2);
        return;
    }

    int sum_i = RowCharacteristic(a[i], colCount);
    int sum_j = RowCharacteristic(a[j], colCount);
    if (sum_i > sum_j)
    {
        int* temp = a[i];
        a[i] = a[j];
        a[j] = temp;
    }
    SortRows(a, rowCount, colCount, i, j + 1);
}
