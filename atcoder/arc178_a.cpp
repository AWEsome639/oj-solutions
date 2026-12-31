#include <cstdio>
#include <vector>

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    std::vector<char> inA(N + 1, 0);
    for (int i = 0; i < M; i++) {
        int a;
        scanf("%d", &a);
        inA[a] = 1;
    }
    if (N == 1) { printf("-1\n"); return 0; }
    if (inA[1] || inA[N]) { printf("-1\n"); return 0; }
    std::vector<char> used(N + 1, 0);
    std::vector<int> res;
    res.reserve(N);
    int ptrSmall = 1;
    for (int p = 1; p <= N; p++) {
        int pick;
        if (inA[p]) {
            pick = 0;
            for (int v = p + 1; v <= N; v++) {
                if (!used[v]) { pick = v; break; }
            }
            if (pick == 0) { printf("-1\n"); return 0; }
        } else {
            while (ptrSmall <= N && used[ptrSmall]) ptrSmall++;
            pick = ptrSmall;
        }
        used[pick] = 1;
        res.push_back(pick);
    }
    for (int i = 0; i < N; i++) printf("%d%c", res[i], i + 1 == N ? '\n' : ' ');
    return 0;
}
