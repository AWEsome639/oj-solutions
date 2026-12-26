#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qn(T);
    int maxN = 1;
    for (int i = 0; i < T; i++) {
        scanf("%d", &qn[i]);
        if (qn[i] > maxN) maxN = qn[i];
    }
    vector<bool> isPrime(maxN + 1, true);
    if (maxN >= 0) isPrime[0] = false;
    if (maxN >= 1) isPrime[1] = false;
    for (int i = 2; (long long)i * i <= maxN; i++) {
        if (isPrime[i]) {
            for (long long j = (long long)i * i; j <= maxN; j += i) isPrime[(int)j] = false;
        }
    }
    vector<bool> reach(maxN + 1, false);
    for (long long y = 0;; y++) {
        long long y2 = y * y;
        long long y4 = y2 * y2;
        if (y4 > maxN) break;
        for (long long x = 0; x * x + y4 <= maxN; x++) {
            reach[(int)(x * x + y4)] = true;
        }
    }
    vector<pair<int, int> > ord(T);
    for (int i = 0; i < T; i++) ord[i] = make_pair(qn[i], i);
    sort(ord.begin(), ord.end());
    vector<int> ans(T, 0);
    int p = 0, cnt = 0;
    while (p < T && ord[p].first < 2) { ans[ord[p].second] = 0; p++; }
    for (int n = 2; n <= maxN; n++) {
        if (isPrime[n] && reach[n]) cnt++;
        while (p < T && ord[p].first == n) {
            ans[ord[p].second] = cnt;
            p++;
        }
    }
    // queries with n < 2 get 0
    string out;
    out.reserve((size_t)T * 8);
    for (int i = 0; i < T; i++) {
        out += to_string(ans[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
