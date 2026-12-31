#include <bits/stdc++.h>
using namespace std;
// AGC058 A: zigzag by at most N adjacent swaps, greedy on triples
int main() {
    int N; if (scanf("%d", &N) != 1) return 0;
    int M = 2 * N;
    vector<int> p(M);
    for (int i = 0; i < M; i++) scanf("%d", &p[i]);
    vector<int> ops;
    for (int k = 1; k <= N; k++) {
        int i = 2 * k - 2;
        if (k == N) {
            if (p[i] > p[i + 1]) { swap(p[i], p[i + 1]); ops.push_back(i + 1); }
            continue;
        }
        int a = p[i], b = p[i + 1], c = p[i + 2];
        int prev = (i > 0) ? p[i - 1] : 0;
        if (a < b && b > c) continue;                         // already good
        if (a < c && c > b) { swap(p[i + 1], p[i + 2]); ops.push_back(i + 2); continue; }
        if (b < a && a > c && (i == 0 || prev > b)) {
            swap(p[i], p[i + 1]); ops.push_back(i + 1); continue;
        }
    }
    printf("%d\n", (int)ops.size());
    for (size_t z = 0; z < ops.size(); z++) printf("%s%d", z ? " " : "", ops[z]);
    printf("\n");
    return 0;
}
