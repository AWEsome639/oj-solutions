#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int k;
ull N;
vector<int> primes;

void gen(int idx, ull cur, const vector<int> &ps, vector<ull> &out) {
    out.push_back(cur);
    for (int i = idx; i < (int)ps.size(); ++i) {
        ull p = ps[i];
        ull nxt = cur;
        while (true) {
            if (nxt > N / p) break;
            nxt *= p;
            gen(i + 1, nxt, ps, out);
        }
    }
}

int main() {
    scanf("%d", &k);
    scanf("%llu", &N);
    primes.resize(k);
    for (int i = 0; i < k; ++i) scanf("%d", &primes[i]);

    vector<int> L, R;
    for (int i = 0; i < k; ++i) {
        if (i % 2 == 0) L.push_back(primes[i]);
        else R.push_back(primes[i]);
    }

    vector<ull> A, B;
    gen(0, 1, L, A);
    gen(0, 1, R, B);
    sort(B.begin(), B.end());
    B.erase(unique(B.begin(), B.end()), B.end());

    ull ans = 1;
    for (size_t i = 0; i < A.size(); ++i) {
        ull a = A[i];
        if (a > N) continue;
        ull limit = N / a;
        auto it = upper_bound(B.begin(), B.end(), limit);
        if (it == B.begin()) continue;
        --it;
        ull cand = a * (*it);
        if (cand <= N && cand > ans) ans = cand;
    }
    printf("%llu\n", ans);
    return 0;
}
// Time: O(P log P), Memory: O(P)
