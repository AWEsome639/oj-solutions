#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<vector<int>> A;
vector<int> B;

int extgcd(int a, int b, int &x, int &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    int x1, y1;
    int g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

int modinv(int a, int p) {
    int x, y;
    extgcd(a, p, x, y);
    return ((x % p) + p) % p;
}

// Solve Ax = b mod p. Returns false if inconsistent.
bool solve_field(int p, vector<int> &sol) {
    vector<vector<int>> a = A;
    vector<int> b = B;
    for (auto &row : a) for (auto &v : row) v %= p;
    for (auto &v : b) v %= p;
    int n = a.size(), m = a[0].size();
    vector<int> where(m, -1);
    int row = 0;
    for (int col = 0; col < m && row < n; col++) {
        int piv = -1;
        for (int r = row; r < n; r++) if (a[r][col] % p != 0) { piv = r; break; }
        if (piv == -1) continue;
        swap(a[row], a[piv]);
        swap(b[row], b[piv]);
        int inv = modinv(a[row][col], p);
        for (int c = col; c < m; c++) a[row][c] = (a[row][c] * inv) % p;
        b[row] = (b[row] * inv) % p;
        for (int r = 0; r < n; r++) {
            if (r == row) continue;
            int f = a[r][col];
            if (f == 0) continue;
            for (int c = col; c < m; c++) a[r][c] = (a[r][c] - f * a[row][c] % p + p) % p;
            b[r] = (b[r] - f * b[row] % p + p) % p;
        }
        where[col] = row;
        row++;
    }
    for (int r = 0; r < n; r++) {
        bool allzero = true;
        for (int c = 0; c < m; c++) if (a[r][c] != 0) { allzero = false; break; }
        if (allzero && b[r] != 0) return false;
    }
    sol.assign(m, 0);
    for (int c = 0; c < m; c++) if (where[c] != -1) sol[c] = b[where[c]];
    return true;
}

int main() {
    scanf("%d %d", &N, &M);
    A.assign(N, vector<int>(M, 0));
    B.assign(N, 0);
    int monthLen[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    for (int i = 0; i < N; i++) {
        int ad, am, bd, bm;
        scanf("%d %d %d %d", &ad, &am, &bd, &bm);
        int adoy = 0, bdoy = 0;
        for (int mth = 0; mth < am - 1; mth++) adoy += monthLen[mth];
        adoy += ad;
        for (int mth = 0; mth < bm - 1; mth++) bdoy += monthLen[mth];
        bdoy += bd;
        B[i] = ((bdoy - adoy) % 365 + 365) % 365;
        for (int j = 0; j < M; j++) scanf("%d", &A[i][j]);
    }
    vector<int> sol5, sol73;
    if (!solve_field(5, sol5)) { printf("-1\n"); return 0; }
    if (!solve_field(73, sol73)) { printf("-1\n"); return 0; }
    // CRT: x = u mod 5, x = v mod 73.
    int inv5 = modinv(5, 73);
    for (int j = 0; j < M; j++) {
        int u = sol5[j], v = sol73[j];
        int k = ((v - u) % 73 + 73) % 73;
        k = k * inv5 % 73;
        int x = u + 5 * k;
        x = ((x % 365) + 365) % 365;
        if (x == 0) x = 365;
        printf("%d\n", x);
    }
    return 0;
}
// Time: O(N*M*min(N,M) + N*M), Memory: O(N*M)
