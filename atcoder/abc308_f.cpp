#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<long long> P(N);
    for (int i = 0; i < N; i++) scanf("%lld", &P[i]);
    vector<long long> L(M), D(M);
    for (int i = 0; i < M; i++) scanf("%lld", &L[i]);
    for (int i = 0; i < M; i++) scanf("%lld", &D[i]);
    vector<int> ord(M);
    for (int i = 0; i < M; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int a, int b) { return L[a] < L[b]; });
    sort(P.begin(), P.end());            /* ascending price */
    priority_queue<long long> pq;        /* available discounts */
    long long total = 0;
    for (int i = 0; i < N; i++) total += P[i];
    size_t ptr = 0;
    for (int i = 0; i < N; i++) {
        while (ptr < (size_t)M && L[ord[ptr]] <= P[i]) {
            pq.push(D[ord[ptr]]);
            ptr++;
        }
        if (!pq.empty()) { total -= pq.top(); pq.pop(); }
    }
    printf("%lld\n", total);
    return 0;
}
