#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct FastScanner {
    static const int SZ = 1 << 20;
    int idx, size;
    char buf[SZ];

    FastScanner() : idx(0), size(0) {}

    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    template <class T>
    bool nextInt(T &out) {
        char c = getChar();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }

        T num = 0;
        while (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            c = getChar();
        }

        out = num * sign;
        return true;
    }
};

struct Event {
    int t;
    ll d;
};

struct Query {
    int t;
    ll y;
    int id;
};

struct BlockDS {
    int N, B, nb;
    vector<ll> raw, lazy;
    vector<vector<pair<ll, int>>> sortedBlock;
    vector<pair<ll, int>> tmpA, tmpB;

    BlockDS(int n) {
        init(n);
    }

    void init(int n) {
        N = n;
        B = 700;
        if (B > N) B = max(1, N);

        nb = (N + B - 1) / B;
        raw.assign(N, 0);
        lazy.assign(nb, 0);
        sortedBlock.resize(nb);
        tmpA.resize(B + 5);
        tmpB.resize(B + 5);

        for (int b = 0; b < nb; ++b) {
            int L = b * B;
            int R = min(N, (b + 1) * B) - 1;
            sortedBlock[b].reserve(R - L + 1);

            for (int i = L; i <= R; ++i) {
                sortedBlock[b].push_back(make_pair(0LL, i));
            }
        }
    }

    void suffixAdd(int pos, ll val) {
        if (pos >= N) return;

        int b = pos / B;
        int L = b * B;

        if (pos == L) {
            for (int k = b; k < nb; ++k) {
                lazy[k] += val;
            }
            return;
        }

        vector<pair<ll, int>> &vec = sortedBlock[b];
        int ca = 0, cb = 0;

        for (size_t i = 0; i < vec.size(); ++i) {
            int idx = vec[i].second;
            if (idx < pos) {
                tmpA[ca++] = vec[i];
            } else {
                raw[idx] += val;
                tmpB[cb++] = make_pair(vec[i].first + val, idx);
            }
        }

        int ia = 0, ib = 0, iw = 0;
        while (ia < ca && ib < cb) {
            if (tmpA[ia] < tmpB[ib]) {
                vec[iw++] = tmpA[ia++];
            } else {
                vec[iw++] = tmpB[ib++];
            }
        }
        while (ia < ca) vec[iw++] = tmpA[ia++];
        while (ib < cb) vec[iw++] = tmpB[ib++];

        for (int k = b + 1; k < nb; ++k) {
            lazy[k] += val;
        }
    }

    ll prefixCount(int len, ll need) {
        if (len <= 0) return 0;
        if (len > N) len = N;

        int last = len - 1;
        int bl = last / B;
        ll ans = 0;

        for (int b = 0; b < bl; ++b) {
            ll key = need - lazy[b];
            vector<pair<ll, int>> &vec = sortedBlock[b];
            pair<ll, int> target = make_pair(key, INT_MIN);
            ans += (ll)(vec.end() - lower_bound(vec.begin(), vec.end(), target));
        }

        ll lz = lazy[bl];
        int L = bl * B;

        for (int i = L; i <= last; ++i) {
            if (raw[i] + lz >= need) {
                ++ans;
            }
        }

        return ans;
    }
};

int main() {
    FastScanner fs;

    int n, q;
    if (!fs.nextInt(n)) return 0;
    fs.nextInt(q);

    vector<ll> a(n + 2);
    for (int i = 1; i <= n; ++i) {
        fs.nextInt(a[i]);
    }

    vector<vector<Event>> addAt(n + 2), remAt(n + 2);
    vector<vector<Query>> askAt(n + 2);
    vector<ll> ans;

    for (int i = 1; i <= q; ++i) {
        int opt;
        fs.nextInt(opt);

        if (opt == 1) {
            int l, r;
            ll x;
            fs.nextInt(l);
            fs.nextInt(r);
            fs.nextInt(x);

            addAt[l].push_back(Event{i, x});

            if (r + 1 <= n) {
                remAt[r + 1].push_back(Event{i, x});
            }
        } else {
            int p;
            ll y;
            fs.nextInt(p);
            fs.nextInt(y);

            int id = (int)ans.size();
            ans.push_back(0);
            askAt[p].push_back(Query{i, y, id});
        }
    }

    BlockDS ds(q + 1);

    for (int p = 1; p <= n; ++p) {
        for (size_t i = 0; i < addAt[p].size(); ++i) {
            ds.suffixAdd(addAt[p][i].t, addAt[p][i].d);
        }

        for (size_t i = 0; i < remAt[p].size(); ++i) {
            ds.suffixAdd(remAt[p][i].t, -remAt[p][i].d);
        }

        for (size_t i = 0; i < askAt[p].size(); ++i) {
            Query &qq = askAt[p][i];
            ans[qq.id] = ds.prefixCount(qq.t, qq.y - a[p]);
        }
    }

    string out;
    out.reserve(ans.size() * 12);

    for (size_t i = 0; i < ans.size(); ++i) {
        out += to_string(ans[i]);
        out += '\n';
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
