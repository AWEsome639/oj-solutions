#include <bits/stdc++.h>
using namespace std;

int n;
int totalSolutions = 0;
vector<int> pos;
bool usedCol[50];
bool usedDiag1[50];
bool usedDiag2[50];

void dfs(int row) {
    if (row > n) {
        ++totalSolutions;
        if (totalSolutions <= 3) {
            for (int i = 1; i <= n; ++i) {
                if (i > 1) printf(" ");
                printf("%d", pos[i]);
            }
            printf("\n");
        }
        return;
    }

    for (int col = 1; col <= n; ++col) {
        int d1 = row + col;
        int d2 = row - col + n;

        if (usedCol[col] || usedDiag1[d1] || usedDiag2[d2]) {
            continue;
        }

        usedCol[col] = true;
        usedDiag1[d1] = true;
        usedDiag2[d2] = true;
        pos[row] = col;

        dfs(row + 1);

        usedCol[col] = false;
        usedDiag1[d1] = false;
        usedDiag2[d2] = false;
    }
}

int main() {
    scanf("%d", &n);

    pos.assign(n + 1, 0);
    memset(usedCol, 0, sizeof(usedCol));
    memset(usedDiag1, 0, sizeof(usedDiag1));
    memset(usedDiag2, 0, sizeof(usedDiag2));

    dfs(1);

    printf("%d\n", totalSolutions);

    return 0;
}
