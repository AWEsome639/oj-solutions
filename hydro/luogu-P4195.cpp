#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static inline int readChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return EOF;
    }
    return ibuf[ipos++];
}

static inline ll readInt() {
    int c = readChar();
    while (c != EOF && (c < '0' || c > '9')) c = readChar();
    if (c == EOF) return -1;
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

ll gcdll(ll a, ll b) {
    while (b) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, x, y);
    ll nx = y;
    ll ny = x - (a / b) * y;
    x = nx;
    y = ny;
    return g;
}

ll modInverse(ll a, ll mod) {
    ll x, y;
    exgcd(a, mod, x, y);
    x %= mod;
    if (x < 0) x += mod;
    return x;
}

struct HashTable {
    vector<ll> key;
    vector<int> val;
    int mask;

    void init(int n) {
        int cap = 1;
        while (cap < n * 2) cap <<= 1;
        key.assign(cap, -1);
        val.assign(cap, 0);
        mask = cap - 1;
    }

    void put(ll k, int v) {
        int pos = (int)((unsigned long long)k * 11995408973635179863ULL &
                        (unsigned long long)mask);
        while (key[pos] != -1) {
            if (key[pos] == k) return;
            pos = (pos + 1) & mask;
        }
        key[pos] = k;
        val[pos] = v;
    }

    int get(ll k) const {
        int pos = (int)((unsigned long long)k * 11995408973635179863ULL &
                        (unsigned long long)mask);
        while (key[pos] != -1) {
            if (key[pos] == k) return val[pos];
            pos = (pos + 1) & mask;
        }
        return -1;
    }
};

ll bsgs(ll a, ll b, ll p) {
    if (p <= 1000) {
        ll cur = 1 % p;
        for (ll y = 0; y < p; ++y) {
            if (cur == b) return y;
            cur = cur * a % p;
        }
        return -1;
    }

    ll m = 1;
    while (m * m < p) ++m;

    HashTable table;
    table.init((int)m);

    ll cur = 1 % p;
    for (int j = 0; j < m; ++j) {
        table.put(cur, j);
        cur = cur * a % p;
    }

    ll invAm = modInverse(cur, p);
    cur = b;
    for (ll i = 0; i <= m; ++i) {
        int j = table.get(cur);
        if (j != -1) return i * m + j;
        cur = cur * invAm % p;
    }
    return -1;
}

ll exbsgs(ll a, ll b, ll p) {
    if (p == 1) return 0;

    a %= p;
    b %= p;

    if (b == 1) return 0;

    ll cnt = 0;
    ll d = 1 % p;
    ll g;

    while ((g = gcdll(a, p)) > 1) {
        if (b % g != 0) return -1;
        b /= g;
        p /= g;
        d = d * (a / g) % p;
        ++cnt;
        if (d == b) return cnt;
    }

    if (p == 1) return cnt;

    ll target = b * modInverse(d, p) % p;
    ll y = bsgs(a, target, p);

    if (y == -1) return -1;
    return cnt + y;
}

int main() {
    string output;
    output.reserve(1 << 20);

    while (true) {
        ll a = readInt();
        if (a < 0) break;
        ll p = readInt();
        ll b = readInt();

        if (a == 0 && p == 0 && b == 0) break;

        ll ans = exbsgs(a, b, p);
        if (ans == -1) {
            output += "No Solution\n";
        } else {
            output += to_string(ans);
            output += '\n';
        }
    }

    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
