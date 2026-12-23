#include <bits/stdc++.h>
using namespace std;
static int parse100(const string &s) {
    size_t p = s.find('.');
    int whole = 0;
    if (p == string::npos) whole = stoi(s);
    else whole = stoi(s.substr(0, p));
    int frac = 0;
    if (p != string::npos) {
        string f = s.substr(p + 1);
        while (f.size() < 2) f.push_back('0');
        frac = (f[0] - '0') * 10 + (f[1] - '0');
    }
    return whole * 100 + frac;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<pair<int,int>> segs;
        segs.reserve(N + 1005);
        for (int i = 0; i < N; ++i) {
            int x1, y1, x2, y2;
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            segs.push_back({min(x1, x2) * 100, max(x1, x2) * 100});
        }
        int Q;
        scanf("%d", &Q);
        while (Q--) {
            int type;
            scanf("%d", &type);
            if (type == 1) {
                int x1, y1, x2, y2;
                scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
                segs.push_back({min(x1, x2) * 100, max(x1, x2) * 100});
            } else {
                char buf[32];
                scanf("%s", buf);
                int pos = parse100(buf);
                int cnt = 0;
                for (auto &s : segs) if (s.first <= pos && pos <= s.second) ++cnt;
                printf("%d\n", cnt);
            }
        }
    }
    return 0;
}
