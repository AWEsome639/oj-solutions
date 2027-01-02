#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int M1 = 1000000007, M2 = 1000000009;
const ll B1 = 911382323, B2 = 972663749;
int sz;
vector<int> f1, f2, r1, r2, ln;
vector<ll> p1, p2;
struct Val { ll f1, f2, r1, r2; int len; };
Val empt = {0, 0, 0, 0, 0};
Val comb(const Val &a, const Val &b) {
    Val c;
    c.f1 = (a.f1 * p1[b.len] + b.f1) % M1;
    c.f2 = (a.f2 * p2[b.len] + b.f2) % M2;
    c.r1 = (b.r1 * p1[a.len] + a.r1) % M1;
    c.r2 = (b.r2 * p2[a.len] + a.r2) % M2;
    c.len = a.len + b.len;
    return c;
}
Val getNode(int i) { return {f1[i], f2[i], r1[i], r2[i], ln[i]}; }
void pull(int i) {
    int l = 2 * i, r = 2 * i + 1;
    f1[i] = (int)((f1[l] * p1[ln[r]] + f1[r]) % M1);
    f2[i] = (int)((f2[l] * p2[ln[r]] + f2[r]) % M2);
    r1[i] = (int)((r1[r] * p1[ln[l]] + r1[l]) % M1);
    r2[i] = (int)((r2[r] * p2[ln[l]] + r2[l]) % M2);
    ln[i] = ln[l] + ln[r];
}
int main(){
    int N, Q;
    scanf("%d %d", &N, &Q);
    static char s[1000005];
    scanf("%s", s);
    sz = 1;
    while (sz < N) sz <<= 1;
    f1.assign(2 * sz, 0); f2.assign(2 * sz, 0);
    r1.assign(2 * sz, 0); r2.assign(2 * sz, 0);
    ln.assign(2 * sz, 0);
    p1.assign(N + 1, 1); p2.assign(N + 1, 1);
    for (int i = 1; i <= N; i++) {
        p1[i] = p1[i - 1] * B1 % M1;
        p2[i] = p2[i - 1] * B2 % M2;
    }
    for (int i = 0; i < N; i++) {
        int v = s[i] - 'a' + 1;
        int p = sz + i;
        f1[p] = f2[p] = r1[p] = r2[p] = v;
        ln[p] = 1;
    }
    for (int i = sz - 1; i >= 1; i--) pull(i);
    static char out[600005];
    int oi = 0;
    for (int qi = 0; qi < Q; qi++) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            int x;
            char c[4];
            scanf("%d %s", &x, c);
            int p = sz + x - 1;
            int v = c[0] - 'a' + 1;
            f1[p] = f2[p] = r1[p] = r2[p] = v;
            p >>= 1;
            while (p >= 1) { pull(p); p >>= 1; }
        } else {
            int L, R;
            scanf("%d %d", &L, &R);
            int l = sz + L - 1, r = sz + R;
            Val lv = empt, rv = empt;
            while (l < r) {
                if (l & 1) { lv = comb(lv, getNode(l)); l++; }
                if (r & 1) { r--; rv = comb(getNode(r), rv); }
                l >>= 1; r >>= 1;
            }
            Val res = comb(lv, rv);
            if (res.f1 == res.r1 && res.f2 == res.r2) {
                const char *yes = "Yes\n";
                for (int k = 0; k < 4; k++) out[oi++] = yes[k];
            } else {
                const char *no = "No\n";
                for (int k = 0; k < 3; k++) out[oi++] = no[k];
            }
        }
    }
    fwrite(out, 1, oi, stdout);
    return 0;
}
