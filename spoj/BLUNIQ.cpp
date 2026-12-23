#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    map<long long, long long> seg;
    string out;
    for (int i = 0; i < N; ++i) {
        int type;
        long long x;
        scanf("%d %lld", &type, &x);
        if (type == 1) {
            auto it = seg.upper_bound(x);
            bool used = false;
            long long l = 0, r = 0;
            auto pv = it;
            if (it != seg.begin()) {
                --pv;
                if (pv->second >= x) { used = true; l = pv->first; r = pv->second; }
            }
            if (!used) {
                bool mergeR = (it != seg.end() && it->first == x + 1);
                bool mergeL = (it != seg.begin() && pv->second == x - 1);
                if (mergeL && mergeR) {
                    pv->second = it->second;
                    seg.erase(it);
                } else if (mergeL) {
                    pv->second = x;
                } else if (mergeR) {
                    long long nr = it->second;
                    seg.erase(it);
                    seg[x] = nr;
                } else {
                    seg[x] = x;
                }
                out += to_string(x);
            } else {
                long long code = r + 1;
                if (it != seg.end() && it->first == code + 1) {
                    pv->second = it->second;
                    seg.erase(it);
                } else {
                    pv->second = code;
                }
                out += to_string(code);
            }
            out.push_back('\n');
        } else {
            auto it = seg.upper_bound(x);
            if (it != seg.begin()) {
                --it;
                long long l = it->first, r = it->second;
                if (x >= l && x <= r) {
                    if (l == r) {
                        seg.erase(it);
                    } else if (x == l) {
                        seg.erase(it);
                        seg[l + 1] = r;
                    } else if (x == r) {
                        it->second = r - 1;
                    } else {
                        it->second = x - 1;
                        seg[x + 1] = r;
                    }
                }
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
