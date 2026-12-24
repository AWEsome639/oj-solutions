#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int N, C;
        scanf("%d %d", &N, &C);
        vector<long long> x(N);
        for (int i = 0; i < N; ++i) scanf("%lld", &x[i]);
        sort(x.begin(), x.end());
        long long lo = 0, hi = x[N - 1] - x[0];
        while (lo < hi) {
            long long mid = lo + (hi - lo + 1) / 2;
            int cnt = 1;
            long long last = x[0];
            for (int i = 1; i < N && cnt < C; ++i) {
                if (x[i] - last >= mid) { last = x[i]; ++cnt; }
            }
            if (cnt >= C) lo = mid;
            else hi = mid - 1;
        }
        out += to_string(lo);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
