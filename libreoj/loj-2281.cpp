#include <bits/stdc++.h>
using namespace std;

static char A[1000005], B[1000005];
static int bit[1000005];
int n;

void add(int x) {
    for (; x <= n; x += x & -x) ++bit[x];
}
int qry(int x) {
    int s = 0;
    for (; x > 0; x -= x & -x) s += bit[x];
    return s;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    scanf("%s", A);
    scanf("%s", B);

    vector<vector<int>> pos(26);
    for (int i = 0; i < n; ++i) pos[B[i] - 'A'].push_back(i);

    vector<int> ptr(26, 0);
    long long inv = 0;
    for (int i = 0; i < n; ++i) {
        int c = A[i] - 'A';
        int g = pos[c][ptr[c]++] + 1;   /* 1-indexed target position */
        inv += (long long)i - qry(g);   /* previous elements that are greater */
        add(g);
    }

    printf("%lld\n", inv);
    return 0;
}
