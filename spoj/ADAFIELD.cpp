#include <cstdio>
#include <set>

int main() {
    static char ob[1 << 24];
    size_t oi = 0;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N, M;
        int Q;
        scanf("%lld %lld %d", &N, &M, &Q);
        std::set<long long> xs, ys;
        std::multiset<long long> gx, gy;
        xs.insert(0); xs.insert(N); gx.insert(N);
        ys.insert(0); ys.insert(M); gy.insert(M);
        for (int i = 0; i < Q; i++) {
            int t; long long v;
            scanf("%d %lld", &t, &v);
            std::set<long long> &s = (t == 0 ? xs : ys);
            std::multiset<long long> &g = (t == 0 ? gx : gy);
            if (s.find(v) == s.end()) {
                std::set<long long>::iterator it = s.lower_bound(v);
                long long nxt = *it, prv = *(--it);
                s.insert(v);
                g.erase(g.find(nxt - prv));
                g.insert(v - prv);
                g.insert(nxt - v);
            }
            long long best = (*gx.rbegin()) * (*gy.rbegin());
            char tmp[32]; int m = 0;
            if (best == 0) tmp[m++] = '0';
            while (best > 0) { tmp[m++] = (char)('0' + (int)(best % 10)); best /= 10; }
            while (m > 0) ob[oi++] = tmp[--m];
            ob[oi++] = '\n';
            if (oi > (1 << 24) - 64) { fwrite(ob, 1, oi, stdout); oi = 0; }
        }
    }
    fwrite(ob, 1, oi, stdout);
    return 0;
}
