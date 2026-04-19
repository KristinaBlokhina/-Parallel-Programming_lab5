#include <climits>
#include <iostream>
#include <vector>
#include <omp.h>
#include <cstdlib>
#include <ctime>

using namespace std;

// Функція для обчислення суми всіх елементів
int sumMatrix(const vector<vector<int>>& matrix) {
    int total = 0;

    #pragma omp parallel for reduction(+:total)
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {
            total += matrix[i][j];
        }
    }

    return total;
}

// Функція для пошуку рядка з мінімальною сумою
void minRowSum(const vector<vector<int>>& matrix, int &minSum, int &minRow) {
    minSum = INT_MAX;
    minRow = -1;

    #pragma omp parallel
    {
        int localMin = INT_MAX;
        int localRow = -1;

        #pragma omp for
        for (int i = 0; i < matrix.size(); i++) {
            int rowSum = 0;
            for (int j = 0; j < matrix[i].size(); j++) {
                rowSum += matrix[i][j];
            }

            if (rowSum < localMin) {
                localMin = rowSum;
                localRow = i;
            }
        }

        #pragma omp critical
        {
            if (localMin < minSum) {
                minSum = localMin;
                minRow = localRow;
            }
        }
    }
}

int main() {
    int rows = 1000, cols = 1000;

    vector<vector<int>> matrix(rows, vector<int>(cols));

    srand(0);

    // Заповнення матриці
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            matrix[i][j] = rand() % 100;

    int totalSum = 0;
    int minSum = 0, minRow = 0;

    double start = omp_get_wtime();

    #pragma omp parallel sections
    {
        #pragma omp section
        {
            totalSum = sumMatrix(matrix);
        }

        #pragma omp section
        {
            minRowSum(matrix, minSum, minRow);
        }
    }

    double end = omp_get_wtime();

    cout << "Total sum: " << totalSum << endl;
    cout << "Min row: " << minRow << " Sum: " << minSum << endl;
    cout << "Time: " << (end - start) << " seconds" << endl;

    return 0;
}