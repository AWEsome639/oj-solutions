#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ]; int pos, len;
    FastInput(): pos(0), len(0) {}
    inline int gc() {
        if (pos >= len) { len = (int)fread(buf, 1, SZ, stdin); pos = 0; if (len <= 0) return -1; }
        return buf[pos++];
    }
    inline int readInt() {
        int c = gc();
        while (c <= ' ' && c != -1) c = gc();
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        return x;
    }
};

struct QNode { int v; int coef; int id; QNode(int vv=0,int cc=0,int ii=0):v(vv),coef(cc),id(ii){} };

int main() {
    FastInput in;
    int N = in.readInt(), K = in.readInt(), Q = in.readInt();
    vector<int> A(N + 1), cnt(K + 1, 0);
    vector<vector<int>> pos(K + 1);
    for (int i = 1; i <= N; ++i) {
        A[i] = in.readInt();
        cnt[A[i]]++;
        pos[A[i]].push_back(i);
    }
    vector<int> p(K + 1);
    for (int i = 1; i <= K; ++i) p[i] = i;
    const int B = 32;
    vector<ll> delta(Q + 1, 0);
    vector<vector<QNode>> vec(K + 1);
    auto calcBefore = [&](int x, int y) -> ll {
        // number of pairs (i<j) with A[i]=x, A[j]=y
        const vector<int> &py = pos[y];
        const vector<int> &px = pos[x];
        int nx = (int)px.size();
        int ptr = 0;
        ll res = 0;
        for (size_t idx = 0; idx < py.size(); ++idx) {
            int sy = py[idx];
            while (ptr < nx && px[ptr] < sy) ptr++;
            res += ptr;
        }
        return res;
    };
    for (int t = 1; t <= Q; ++t) {
        int j = in.readInt();
        int a = p[j], b = p[j + 1];
        // old order: a then b. new order: b then a.
        p[j] = b; p[j + 1] = a;
        int x = b, y = a; // new left, new right
        ll prod = (ll)cnt[x] * cnt[y];
        if (cnt[x] <= B && cnt[y] <= B) {
            ll wxy = calcBefore(x, y);
            delta[t] = prod - 2 * wxy;
        } else if (cnt[x] > B) {
            delta[t] += prod;
            vec[x].push_back(QNode(y, -2, t));
        } else {
            delta[t] -= prod;
            vec[y].push_back(QNode(x, 2, t));
        }
    }
    vector<ll> f(K + 1, 0);
    for (int h = 1; h <= K; ++h) {
        if (vec[h].empty()) continue;
        for (int i = 1; i <= K; ++i) f[i] = 0;
        int tmp = 0;
        for (int j = 1; j <= N; ++j) {
            if (A[j] == h) tmp++;
            f[A[j]] += tmp;
        }
        const vector<QNode> &vh = vec[h];
        for (size_t i = 0; i < vh.size(); ++i) {
            delta[vh[i].id] += (ll)vh[i].coef * f[vh[i].v];
        }
    }
    // initial inversion count for target order 1..K
    vector<int> bit(K + 1, 0);
    ll inv = 0;
    for (int i = 1; i <= N; ++i) {
        int v = A[i];
        int s = 0;
        for (int x = v; x > 0; x -= x & -x) s += bit[x];
        inv += (ll)(i - 1) - s;
        for (int x = v; x <= K; x += x & -x) bit[x]++;
    }
    string out;
    out.reserve((size_t)Q * 12);
    char nb[24];
    ll cur = inv;
    for (int t = 1; t <= Q; ++t) {
        cur += delta[t];
        int len = 0;
        ll x = cur < 0 ? -cur : cur;
        if (x == 0) nb[len++] = '0';
        else while (x > 0) { nb[len++] = (char)('0' + x % 10); x /= 10; }
        if (cur < 0) out += '-';
        while (len--) out += nb[len];
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
