#include <bits/stdc++.h>
using namespace std;
static vector<int> bestEndPal(const vector<int> &a) {
    int n = (int)a.size();
    vector<int> d1(n), d2(n);
    // odd palindromes
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && a[i - k] == a[i + k]) ++k;
        d1[i] = k;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    // even palindromes (center between i-1 and i)
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && a[i - k - 1] == a[i + k]) ++k;
        d2[i] = k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }
    vector<int> best(n);
    vector<int> qOdd, qEven;
    qOdd.reserve(n); qEven.reserve(n);
    int ho = 0, he = 0;
    for (int e = 0; e < n; ++e) {
        qOdd.push_back(e);
        while (ho < (int)qOdd.size() && qOdd[ho] + d1[qOdd[ho]] - 1 < e) ++ho;
        int c = qOdd[ho];
        int b = 2 * (e - c) + 1;
        if (d2[e] > 0) qEven.push_back(e);
        while (he < (int)qEven.size() && qEven[he] + d2[qEven[he]] - 1 < e) ++he;
        if (he < (int)qEven.size()) {
            int ce = qEven[he];
            int len = 2 * (e - ce + 1);
            if (len > b) b = len;
        }
        best[e] = b;
    }
    return best;
}
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) scanf("%d", &a[i]);
    if (N < 2) { printf("0\n"); return 0; }
    vector<int> endBest = bestEndPal(a);
    vector<int> rev(a.rbegin(), a.rend());
    vector<int> revEnd = bestEndPal(rev);
    vector<int> startBest(N);
    for (int i = 0; i < N; ++i) startBest[i] = revEnd[N - 1 - i];
    for (int i = 1; i < N; ++i) endBest[i] = max(endBest[i], endBest[i - 1]);
    for (int i = N - 2; i >= 0; --i) startBest[i] = max(startBest[i], startBest[i + 1]);
    long long ans = 0;
    for (int i = 0; i + 1 < N; ++i)
        ans = max(ans, 1LL * endBest[i] * startBest[i + 1]);
    printf("%lld\n", ans);
    return 0;
}
