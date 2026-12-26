#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, rs, cs;
    cin >> H >> W >> rs >> cs;
    int N;
    cin >> N;

    map<ll, vector<ll>> rowWalls, colWalls;
    for (int i = 0; i < N; i++) {
        ll r, c;
        cin >> r >> c;
        rowWalls[r].push_back(c);
        colWalls[c].push_back(r);
    }
    for (auto &kv : rowWalls) sort(kv.second.begin(), kv.second.end());
    for (auto &kv : colWalls) sort(kv.second.begin(), kv.second.end());

    int Q;
    cin >> Q;
    ll r = rs, c = cs;

    while (Q--) {
        char d;
        ll l;
        cin >> d >> l;

        if (d == 'L' || d == 'R') {
            ll target = c + (d == 'L' ? -l : l);
            auto it = rowWalls.find(r);
            if (d == 'L') {
                ll minC = 1;
                if (it != rowWalls.end()) {
                    auto &v = it->second;
                    auto p = lower_bound(v.begin(), v.end(), c);
                    if (p != v.begin()) {
                        --p;
                        minC = max(minC, *p + 1);
                    }
                }
                c = max(target, minC);
            } else {
                ll maxC = W;
                if (it != rowWalls.end()) {
                    auto &v = it->second;
                    auto p = upper_bound(v.begin(), v.end(), c);
                    if (p != v.end()) {
                        maxC = min(maxC, *p - 1);
                    }
                }
                c = min(target, maxC);
            }
        } else {
            ll target = r + (d == 'U' ? -l : l);
            auto it = colWalls.find(c);
            if (d == 'U') {
                ll minR = 1;
                if (it != colWalls.end()) {
                    auto &v = it->second;
                    auto p = lower_bound(v.begin(), v.end(), r);
                    if (p != v.begin()) {
                        --p;
                        minR = max(minR, *p + 1);
                    }
                }
                r = max(target, minR);
            } else {
                ll maxR = H;
                if (it != colWalls.end()) {
                    auto &v = it->second;
                    auto p = upper_bound(v.begin(), v.end(), r);
                    if (p != v.end()) {
                        maxR = min(maxR, *p - 1);
                    }
                }
                r = min(target, maxR);
            }
        }

        cout << r << " " << c << "\n";
    }
    return 0;
}
