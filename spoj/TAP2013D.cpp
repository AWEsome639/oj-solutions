#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, F;
    if (scanf("%d %d", &N, &F) != 2) return 0;
    long long A, B, C;
    scanf("%lld %lld %lld", &A, &B, &C);
    vector<int> team(N + 1);
    team[1] = (int)(A % F);
    for (int i = 2; i <= N; ++i) team[i] = (int)((B * team[i - 1] + C) % F);
    unordered_map<int, set<int>> pos;
    pos.reserve(N * 2);
    for (int i = 1; i <= N; ++i) pos[team[i]].insert(i);
    int M;
    if (scanf("%d", &M) != 1) return 0;
    string out;
    for (int q = 0; q < M; ++q) {
        int I, E;
        scanf("%d %d", &I, &E);
        int old = team[I];
        pos[old].erase(I);
        auto &s = pos[E];
        s.insert(I);
        team[I] = E;
        int dccw = N, dcw = N;
        if (s.size() > 1) {
            auto it = s.upper_bound(I);
            int nxt = (it == s.end()) ? *s.begin() : *it;
            dcw = (nxt > I) ? (nxt - I) : (N - I + nxt);
            it = s.lower_bound(I);
            int prv;
            if (it == s.begin()) prv = *s.rbegin();
            else { --it; prv = *it; }
            dccw = (prv < I) ? (I - prv) : (N - prv + I);
        }
        out += to_string(dccw);
        out.push_back(' ');
        out += to_string(dcw);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
