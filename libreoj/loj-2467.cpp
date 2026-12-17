#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 25];
static int ipos_, ilen_;
static inline int readInt() {
    if (ipos_ >= ilen_) {
        ilen_ = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos_ = 0;
        if (ilen_ <= 0) return -1;
    }
    while (ipos_ < ilen_ && (ibuf[ipos_] < '0' || ibuf[ipos_] > '9')) ipos_++;
    int x = 0;
    while (ipos_ < ilen_ && ibuf[ipos_] >= '0' && ibuf[ipos_] <= '9') { x = x * 10 + (ibuf[ipos_] - '0'); ipos_++; }
    return x;
}

int main() {
    int k = readInt(), p = readInt(), q = readInt();
    vector<int> c(k + 1, 0);
    long long n = 0;
    for (int i = 1; i <= k; i++) { c[i] = readInt(); n += c[i]; }

    // Special case n == 1
    if (n == 1) {
        if (p == q && c[p] == 1) printf("%d\n", p);
        else printf("0\n");
        return 0;
    }
    // Feasibility test for F(c, p, q):
    if (p == q) {
        bool ok = (c[p] >= 2);
        for (int i = 1; i <= k && ok; i++) {
            long long lim = (i == p) ? (n + 1) / 2 : (n - 1) / 2;
            if (c[i] > lim) ok = false;
        }
        if (!ok) { printf("0\n"); return 0; }
    } else {
        bool ok = true;
        for (int i = 1; i <= k && ok; i++) {
            long long lim = (i == p || i == q) ? n / 2 : (n - 1) / 2;
            if (c[i] > lim) ok = false;
        }
        if (!ok) { printf("0\n"); return 0; }
    }

    vector<int> ans;
    ans.reserve((size_t)n);
    ans.push_back(p);
    c[p]--;
    int prev = p;

    priority_queue<pair<int,int> > heap;
    for (int i = 1; i <= k; i++) if (c[i] > 0) heap.push(make_pair(c[i], i));

    const int KTOP = 3;
    vector<pair<int,int> > top;
    top.reserve(KTOP);

    for (long long pos = 1; pos < n; pos++) {
        long long L = n - pos; // remaining length (including this position)

        // Extract up to KTOP distinct valid (count, color), then push back.
        top.clear();
        while ((int)top.size() < KTOP && !heap.empty()) {
            pair<int,int> e = heap.top(); heap.pop();
            if (e.first <= 0 || c[e.second] != e.first) continue; // stale
            top.push_back(e);
        }
        for (size_t j = 0; j < top.size(); j++) heap.push(top[j]);

        int chosen = -1;
        if (L == 1) {
            if (q != prev && c[q] == 1) chosen = q;
        } else {
            int B = (int)((L - 1) / 2);
            int target = -1;
            int bigCnt = 0;
            for (size_t j = 0; j < top.size(); j++) {
                if (top[j].second != q && top[j].first > B) { bigCnt++; if (target == -1) target = top[j].second; }
            }
            int cand[4]; int nc = 0;
            if (bigCnt == 0) {
                cand[nc++] = q;
                for (size_t j = 0; j < top.size() && nc < 4; j++)
                    if (top[j].second != q && top[j].second != prev) cand[nc++] = top[j].second;
            } else if (bigCnt == 1) {
                cand[nc++] = target;
                cand[nc++] = q;
            } else {
                cand[nc++] = q;
            }
            for (int ci = 0; ci < nc && chosen == -1; ci++) {
                int x = cand[ci];
                if (x == prev || c[x] <= 0) continue;
                bool ok;
                if (x == q) {
                    ok = (c[q] >= 2 && (long long)c[q] <= (L + 1) / 2);
                    if (ok) {
                        int mx = 0;
                        for (size_t j = 0; j < top.size(); j++)
                            if (top[j].second != q) { mx = top[j].first; break; }
                        ok = (mx <= (L - 1) / 2);
                    }
                } else {
                    ok = (c[q] >= 1 && (long long)c[x] <= L / 2 && (long long)c[q] <= L / 2);
                    if (ok) {
                        int mx = 0;
                        for (size_t j = 0; j < top.size(); j++)
                            if (top[j].second != q && top[j].second != x) { mx = top[j].first; break; }
                        ok = (mx <= (L - 1) / 2);
                    }
                }
                if (ok) chosen = x;
            }
        }
        if (chosen == -1) { printf("0\n"); return 0; }
        ans.push_back(chosen);
        c[chosen]--;
        prev = chosen;
        if (c[chosen] > 0) heap.push(make_pair(c[chosen], chosen));
    }
    if (prev != q) { printf("0\n"); return 0; }

    // output
    {
        string out;
        out.reserve((size_t)n * 7 + 2);
        char tmp[16];
        for (long long i = 0; i < n; i++) {
            int x = ans[i];
            int len = 0;
            if (x == 0) tmp[len++] = '0';
            while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
            while (len > 0) out.push_back(tmp[--len]);
            out.push_back(i + 1 == n ? '\n' : ' ');
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
