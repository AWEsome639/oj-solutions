#include <bits/stdc++.h>
using namespace std;
struct Seg { int r; string val; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    string S;
    cin >> S;
    map<int, Seg> segs;
    segs[1] = {N, S};
    string out;
    while (Q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "SPLIT") {
            int X;
            string S1, S2;
            cin >> X >> S1 >> S2;
            auto it = prev(segs.upper_bound(X));
            int l = it->first, r = it->second.r;
            string cur = it->second.val;
            segs.erase(it);
            if (l < X) segs[l] = {X - 1, S1};
            segs[X] = {X, cur};
            if (X < r) segs[X + 1] = {r, S2};
        } else {
            int X;
            cin >> X;
            auto it = prev(segs.upper_bound(X));
            out += it->second.val;
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
