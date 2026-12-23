#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ull N;
        int Q;
        scanf("%llu %d", &N, &Q);
        vector<int> q(Q);
        for (int i = 0; i < Q; ++i) scanf("%d", &q[i]);
        if (q.empty() || q.back() == 1) {
            out += "0\n";
            continue;
        }
        ull cap = N + 1;
        __int128 pm2 = 0, pm1 = 1, qm2 = 1, qm1 = 0;
        for (int i = 0; i < Q; ++i) {
            __int128 qi = q[i];
            __int128 p = qi * pm1 + pm2;
            __int128 qq = qi * qm1 + qm2;
            if (p > (__int128)cap) p = cap;
            if (qq > (__int128)cap) qq = cap;
            pm2 = pm1; pm1 = p;
            qm2 = qm1; qm1 = qq;
        }
        ull P = (ull)pm1;
        if (P == 0 || P > N) { out += "0\n"; continue; }
        ull cnt = N / P;
        out += to_string(cnt);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
