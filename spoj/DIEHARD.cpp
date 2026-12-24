#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static inline u64 enc(int h, int a, int last) {
    return ((u64)h << 32) | ((u64)a << 2) | (u64)last;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const int dh[3] = {+3, -5, -20};
    const int da[3] = {+2, -10, +5};
    string out;
    while (T--) {
        int H, A;
        scanf("%d %d", &H, &A);
        unordered_set<u64> cur, nxt;
        cur.reserve(4096); nxt.reserve(4096);
        cur.insert(enc(H, A, 3));
        int ans = 0;
        while (!cur.empty()) {
            nxt.clear();
            for (u64 key : cur) {
                int h = (int)(key >> 32);
                int a = (int)((key >> 2) & 0x3fffffffULL);
                int last = (int)(key & 3ULL);
                for (int nl = 0; nl < 3; ++nl) {
                    if (nl == last) continue;
                    int nh = h + dh[nl], na = a + da[nl];
                    if (nh > 0 && na > 0) nxt.insert(enc(nh, na, nl));
                }
            }
            if (nxt.empty()) break;
            ++ans;
            cur.swap(nxt);
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
