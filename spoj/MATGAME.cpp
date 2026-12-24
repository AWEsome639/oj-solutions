#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N, M;
        scanf("%d %d", &N, &M);
        int totalXor = 0;
        for (int i = 0; i < N; ++i) {
            vector<int> row(M);
            for (int j = 0; j < M; ++j) scanf("%d", &row[j]);
            int g = 0;
            for (int j = M - 1; j >= 0; --j) {
                int a = row[j];
                if (a <= g) g = a - 1;
                else g = a;
            }
            totalXor ^= g;
        }
        puts(totalXor ? "FIRST" : "SECOND");
    }
    return 0;
}
