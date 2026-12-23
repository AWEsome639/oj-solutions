#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<int> must(K);
        for (int i = 0; i < K; ++i) scanf("%d", &must[i]);
        sort(must.begin(), must.end());
        bool invalid = false;
        for (int i = 1; i < K; ++i) if (must[i] == must[i - 1] + 1) { invalid = true; break; }
        if (invalid) { out += "0\n"; continue; }
        long long ans = K;
        int leftLen = must[0] - 2;
        if (leftLen > 0) ans += (leftLen + 1) / 2;
        for (int i = 1; i < K; ++i) {
            int len = must[i] - must[i - 1] - 3;
            if (len > 0) ans += (len + 1) / 2;
        }
        int rightLen = N - must[K - 1] - 1;
        if (rightLen > 0) ans += (rightLen + 1) / 2;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
