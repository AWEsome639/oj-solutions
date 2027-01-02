#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<long long> S(N - 1);
    for (int i = 0; i < N - 1; i++) scanf("%lld", &S[i]);
    vector<long long> X(M);
    for (int i = 0; i < M; i++) scanf("%lld", &X[i]);
    vector<long long> c(N);
    vector<int> sg(N);
    c[0] = 0; sg[0] = 1;
    for (int i = 1; i < N; i++) {
        c[i] = S[i - 1] - c[i - 1];
        sg[i] = -sg[i - 1];
    }
    vector<long long> cand;
    cand.reserve((size_t)N * M + 10);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            long long v = X[j] - c[i];
            cand.push_back(sg[i] > 0 ? v : -v);
        }
    }
    sort(cand.begin(), cand.end());
    long long best = 0;
    int run = 0;
    for (size_t i = 0; i < cand.size(); i++) {
        if (i > 0 && cand[i] == cand[i - 1]) run++;
        else run = 1;
        if (run > best) best = run;
    }
    printf("%lld\n", best);
    return 0;
}
