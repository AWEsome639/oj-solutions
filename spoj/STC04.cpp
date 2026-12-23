#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    string s;
    char buf[1000005];
    scanf("%s", buf);
    s = buf;
    vector<int> pos[26];
    for (int i = 0; i < N; ++i) pos[s[i] - 'a'].push_back(i);
    long long ans = 0;
    const long long NEG = -(1LL << 60);
    for (int a = 0; a < 26; ++a) {
        if (pos[a].empty()) continue;
        for (int b = 0; b < 26; ++b) {
            if (a == b || pos[b].empty()) continue;
            size_t ia = 0, ib = 0;
            long long noB = 0, withB = NEG;
            while (ia < pos[a].size() || ib < pos[b].size()) {
                if (ib == pos[b].size() || (ia < pos[a].size() && pos[a][ia] < pos[b][ib])) {
                    if (withB > NEG / 2) ++withB;
                    ++noB;
                    ++ia;
                } else {
                    long long cand = -1;
                    if (withB > NEG / 2) cand = max(cand, withB - 1);
                    cand = max(cand, noB - 1);
                    withB = cand;
                    noB = 0;
                    ++ib;
                }
                if (withB > ans) ans = withB;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
