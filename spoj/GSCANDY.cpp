#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    const long long NEG = -(1LL << 60);
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<long long> col(N);
        for (int i = 0; i < N; ++i) scanf("%lld", &col[i]);
        vector<long long> vals = col;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int K = (int)vals.size();
        vector<vector<long long>> best(K);
        vector<long long> bestColor(K, 0);
        long long answer = 0;
        for (int i = 0; i < N; ++i) {
            int c = (int)(lower_bound(vals.begin(), vals.end(), col[i]) - vals.begin());
            long long maxOther = 0;
            for (int d = 0; d < K; ++d) {
                if (d != c && bestColor[d] > maxOther) maxOther = bestColor[d];
            }
            long long startVal = 1 + maxOther;
            int oldSize = (int)best[c].size();
            best[c].push_back(NEG); // extend capacity for a new maximum run length oldSize+1
            for (int len = oldSize + 1; len >= 2; --len) {
                long long prev = best[c][len - 2];
                if (prev > NEG / 2) {
                    long long val = prev + len;
                    if (val > best[c][len - 1]) best[c][len - 1] = val;
                    if (val > bestColor[c]) bestColor[c] = val;
                }
            }
            if (startVal > best[c][0]) best[c][0] = startVal;
            if (startVal > bestColor[c]) bestColor[c] = startVal;
            if (bestColor[c] > answer) answer = bestColor[c];
        }
        out += to_string(answer);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
