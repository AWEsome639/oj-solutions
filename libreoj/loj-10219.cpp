// LOJ 10219 「一本通 6.5 例 1」矩阵 A×B
// 三重循环矩阵乘法，O(n*m*p)，累加用 long long
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<long long>> A(n, vector<long long>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) scanf("%lld", &A[i][j]);
    int p;
    scanf("%d", &p);
    vector<vector<long long>> B(m, vector<long long>(p)), C(n, vector<long long>(p, 0));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < p; ++j) scanf("%lld", &B[i][j]);
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < m; ++k) {
            if (A[i][k] == 0) continue;
            long long aik = A[i][k];
            for (int j = 0; j < p; ++j) C[i][j] += aik * B[k][j];
        }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < p; ++j) printf(j ? " %lld" : "%lld", C[i][j]);
        printf("\n");
    }
    return 0;
}
