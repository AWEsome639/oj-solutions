#include <cstdio>
#include <unordered_map>

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    std::unordered_map<long long, long long> nxt, prv;
    const long long NONE = -1;
    long long head = 0, first = 0, prev = 0;
    for (int i = 0; i < N; ++i) {
        long long a;
        scanf("%lld", &a);
        if (i == 0) { first = a; head = a; prv[a] = NONE; }
        else { nxt[prev] = a; prv[a] = prev; }
        prev = a;
    }
    nxt[prev] = NONE;
    int Q;
    scanf("%d", &Q);
    while (Q--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            long long x, y;
            scanf("%lld %lld", &x, &y);
            long long q = nxt.count(x) ? nxt[x] : NONE;
            nxt[x] = y;
            prv[y] = x;
            nxt[y] = q;
            if (q != NONE) prv[q] = y;
        } else {
            long long x;
            scanf("%lld", &x);
            long long p = prv.count(x) ? prv[x] : NONE;
            long long q = nxt.count(x) ? nxt[x] : NONE;
            if (p == NONE) head = q;
            else nxt[p] = q;
            if (q != NONE) prv[q] = p;
            nxt.erase(x);
            prv.erase(x);
        }
    }
    long long cur = head;
    int firstOut = 1;
    while (cur != NONE) {
        if (!firstOut) putchar(' ');
        printf("%lld", cur);
        firstOut = 0;
        cur = nxt.count(cur) ? nxt[cur] : NONE;
    }
    putchar('\n');
    return 0;
}
