#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<int> a(N);
        for (int i = 0; i < N; ++i) scanf("%d", &a[i]);
        sort(a.begin(), a.end());
        long long equalPairs = 0;
        bool dup = false;
        int i = 0;
        while (i < N) {
            int j = i;
            while (j < N && a[j] == a[i]) ++j;
            long long f = j - i;
            if (f >= 2) { dup = true; equalPairs += f * (f - 1) / 2; }
            i = j;
        }
        long long total = 1LL * N * (N - 1) / 2;
        long long ans = (total - equalPairs) + (dup ? 1 : 0);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
