#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) scanf("%lld", &a[i]);
    vector<long long> b = a;
    sort(b.begin(), b.end());
    unordered_map<long long, int> rank;
    rank.reserve((size_t)N * 2 + 10);
    for (int i = 0; i < N; i++) rank[b[i]] = i;
    long long bad = 0;
    for (int i = 0; i < N; i++) {
        int r = rank[a[i]];
        if (((i & 1) != (r & 1))) bad++;
    }
    printf("%lld\n", bad / 2);
    return 0;
}
