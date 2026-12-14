#include <bits/stdc++.h>
using namespace std;

int n;
int board[5][7];
int pathX[6], pathY[6], pathG[6];
bool found;

void gravity(int b[5][7]) {
    for (int x = 0; x < 5; x++) {
        int w = 0;
        for (int y = 0; y < 7; y++)
            if (b[x][y] != 0) { b[x][w] = b[x][y]; w++; }
        for (int y = w; y < 7; y++) b[x][y] = 0;
    }
}

bool eliminate(int b[5][7]) {
    bool removed = false;
    while (true) {
        bool dead[5][7];
        memset(dead, 0, sizeof(dead));
        bool any = false;
        for (int y = 0; y < 7; y++) {
            int x = 0;
            while (x < 5) {
                if (b[x][y] == 0) { x++; continue; }
                int z = x;
                while (z < 5 && b[z][y] == b[x][y]) z++;
                if (z - x >= 3) { for (int k = x; k < z; k++) dead[k][y] = true; }
                x = z;
            }
        }
        for (int x = 0; x < 5; x++) {
            int y = 0;
            while (y < 7) {
                if (b[x][y] == 0) { y++; continue; }
                int z = y;
                while (z < 7 && b[x][z] == b[x][y]) z++;
                if (z - y >= 3) { for (int k = y; k < z; k++) dead[x][k] = true; }
                y = z;
            }
        }
        for (int x = 0; x < 5; x++)
            for (int y = 0; y < 7; y++)
                if (dead[x][y]) { b[x][y] = 0; any = true; }
        if (!any) break;
        removed = true;
        gravity(b);
    }
    return removed;
}

bool emptyBoard(int b[5][7]) {
    for (int x = 0; x < 5; x++)
        for (int y = 0; y < 7; y++)
            if (b[x][y] != 0) return false;
    return true;
}

bool dfs(int depth, int b[5][7]) {
    if (depth == n) return emptyBoard(b);
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 7; y++) {
            if (b[x][y] == 0) continue;
            for (int g = 1; g >= -1; g -= 2) {
                int nx = x + g;
                if (nx < 0 || nx >= 5) continue;
                if (b[nx][y] == b[x][y]) continue;
                int nb[5][7];
                memcpy(nb, b, sizeof(nb));
                swap(nb[x][y], nb[nx][y]);
                gravity(nb);
                eliminate(nb);
                pathX[depth] = x; pathY[depth] = y; pathG[depth] = g;
                if (dfs(depth + 1, nb)) return true;
            }
        }
    }
    return false;
}

int main() {
    scanf("%d", &n);
    for (int x = 0; x < 5; x++) {
        int v, y = 0;
        while (scanf("%d", &v) == 1 && v != 0) {
            board[x][y++] = v;
        }
    }
    found = false;
    if (dfs(0, board)) {
        for (int i = 0; i < n; i++)
            printf("%d %d %d\n", pathX[i], pathY[i], pathG[i]);
    } else {
        printf("-1\n");
    }
    return 0;
}
// Time: O(branch^n * 35), Memory: O(n * 35)
