#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1605;

int main() {
    int m, n;
    scanf("%d %d", &m, &n);
    int N = m * n;
    vector<bitset<MAXV>> a(N);
    auto idx = [&](int i, int j) { return i * n + j; };

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int r = idx(i, j);
            a[r].set(r);
            if (i > 0) a[r].set(idx(i - 1, j));
            if (i + 1 < m) a[r].set(idx(i + 1, j));
            if (j > 0) a[r].set(idx(i, j - 1));
            if (j + 1 < n) a[r].set(idx(i, j + 1));
        }
    }

    vector<int> where(N, -1);
    int pivot = 0;
    for (int col = 0; col < N; col++) {
        int sel = -1;
        for (int r = pivot; r < N; r++) if (a[r][col]) { sel = r; break; }
        if (sel == -1) continue;
        swap(a[pivot], a[sel]);
        for (int r = 0; r < N; r++) {
            if (r != pivot && a[r][col]) a[r] ^= a[pivot];
        }
        where[col] = pivot;
        pivot++;
    }

    vector<int> sol(N, 0);
    for (int c = 0; c < N; c++) if (where[c] == -1) sol[c] = 1;
    for (int c = 0; c < N; c++) {
        if (where[c] == -1) continue;
        int r = where[c];
        int v = 0;
        for (int d = 0; d < N; d++) {
            if (d != c && a[r][d]) v ^= sol[d];
        }
        sol[c] = v;
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d%c", sol[idx(i, j)], j + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
// Time: O(N^3 / 64), Memory: O(N^2 / 64)
