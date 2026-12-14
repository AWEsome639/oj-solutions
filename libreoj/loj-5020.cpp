#include <bits/stdc++.h>
using namespace std;
const int MAXN = 705;
int n;
bitset<MAXN> mat[MAXN];
bitset<MAXN> tmp[MAXN];
void square() {
    for (int i = 0; i < n; i++) {
        tmp[i].reset();
        for (int k = 0; k < n; k++)
            if (mat[i][k]) tmp[i] ^= mat[k];
    }
    for (int i = 0; i < n; i++) mat[i] = tmp[i];
}
int main() {
    long long d;
    scanf("%d %lld", &n, &d);
    string s;
    cin >> s;
    bitset<MAXN> v;
    for (int i = 0; i < n; i++) v[i] = s[i] - '0';
    for (int i = 0; i < n - 1; i++) mat[i][i+1] = 1;
    mat[n-1][0] = 1;
    mat[n-1][1] = 1;
    while (d > 0) {
        if (d & 1) {
            bitset<MAXN> nv;
            for (int i = 0; i < n; i++) {
                int parity = 0;
                for (int k = 0; k < n; k++)
                    if (mat[i][k]) parity ^= v[k];
                nv[i] = parity;
            }
            v = nv;
        }
        d >>= 1;
        if (d > 0) square();
    }
    for (int i = 0; i < n; i++) putchar('0' + v[i]);
    putchar('\n');
    return 0;
}
// Time: O(n^3 / 64 * log d), Memory: O(n^2 / 64)
