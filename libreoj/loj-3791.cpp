#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcdll(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

struct Key {
    ll v[6];
    bool operator==(const Key& o) const {
        for (int i = 0; i < 6; i++) if (v[i] != o.v[i]) return false;
        return true;
    }
};

struct KeyHash {
    size_t operator()(const Key& k) const {
        unsigned long long h = 1469598103934665603ULL;
        for (int i = 0; i < 6; i++) {
            unsigned long long x = (unsigned long long)k.v[i];
            h ^= x + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
            h *= 1099511628211ULL;
        }
        return (size_t)h;
    }
};

struct Coder {
    unordered_map<Key, int, KeyHash> mp;
    vector<Key> keys;
    int getId(const Key& k) {
        unordered_map<Key, int, KeyHash>::iterator it = mp.find(k);
        if (it != mp.end()) return it->second;
        int id = (int)keys.size();
        mp.insert(make_pair(k, id));
        keys.push_back(k);
        return id;
    }
};

static inline void normFrac(ll num, ll den, ll& on, ll& od) {
    if (den < 0) { num = -num; den = -den; }
    if (num == 0) { on = 0; od = 1; return; }
    ll g = gcdll(num, den);
    on = num / g; od = den / g;
}

// Encode consecutive edge pairs of a point sequence into symbol ids.
vector<int> encodeSeq(const vector<pair<ll,ll> >& pts, Coder& c) {
    vector<int> res;
    int k = (int)pts.size();
    if (k < 3) return res;
    res.reserve(k - 2);
    ll pdx = pts[1].first - pts[0].first, pdy = pts[1].second - pts[0].second;
    ll pLa = pdx * pdx + pdy * pdy;
    for (int i = 1; i + 1 < k; i++) {
        ll adx = pdx, ady = pdy, La = pLa;
        ll bdx = pts[i+1].first - pts[i].first;
        ll bdy = pts[i+1].second - pts[i].second;
        ll Lb = bdx * bdx + bdy * bdy;
        ll cross = adx * bdy - ady * bdx;
        ll dot = adx * bdx + ady * bdy;
        Key key;
        normFrac(Lb, La, key.v[0], key.v[1]);
        normFrac(cross, La, key.v[2], key.v[3]);
        normFrac(dot, La, key.v[4], key.v[5]);
        res.push_back(c.getId(key));
        pdx = bdx; pdy = bdy; pLa = Lb;
    }
    return res;
}

struct Node {
    unordered_map<int, int> nx;
    int fail;
    ll cnt;
    Node() : fail(0), cnt(0) {}
};

vector<Node> tr;

int insertSeq(const vector<int>& s) {
    int v = 0;
    for (size_t i = 0; i < s.size(); i++) {
        int ch = s[i];
        unordered_map<int, int>::iterator it = tr[v].nx.find(ch);
        if (it == tr[v].nx.end()) {
            int u = (int)tr.size();
            tr[v].nx.insert(make_pair(ch, u));
            tr.push_back(Node());
            v = u;
        } else {
            v = it->second;
        }
    }
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<pair<ll,ll> > > pats(m);
    for (int i = 0; i < m; i++) {
        int k; cin >> k;
        pats[i].resize(k);
        for (int j = 0; j < k; j++) cin >> pats[i][j].first >> pats[i][j].second;
    }
    vector<pair<ll,ll> > target(n);
    for (int i = 0; i < n; i++) cin >> target[i].first >> target[i].second;

    Coder coder;
    tr.clear();
    tr.reserve(1024);
    tr.push_back(Node());

    vector<int> end1(m, -1), end2(m, -1);
    for (int i = 0; i < m; i++) {
        int k = (int)pats[i].size();
        if (k < 3) continue;
        vector<int> seq = encodeSeq(pats[i], coder);
        // reflected sequence: negate the cross component of every symbol
        vector<int> refseq(seq.size());
        for (size_t j = 0; j < seq.size(); j++) {
            Key kk = coder.keys[seq[j]];
            kk.v[2] = -kk.v[2];
            refseq[j] = coder.getId(kk);
        }
        end1[i] = insertSeq(seq);
        end2[i] = insertSeq(refseq);
    }

    // Build failure links (BFS).
    vector<int> order;
    order.reserve(tr.size() + 1);
    vector<int> q;
    for (unordered_map<int,int>::iterator it = tr[0].nx.begin(); it != tr[0].nx.end(); ++it) {
        tr[it->second].fail = 0;
        q.push_back(it->second);
    }
    for (size_t qi = 0; qi < q.size(); qi++) {
        int v = q[qi];
        order.push_back(v);
        for (unordered_map<int,int>::iterator it = tr[v].nx.begin(); it != tr[v].nx.end(); ++it) {
            int ch = it->first, u = it->second;
            int f = tr[v].fail;
            while (f) {
                unordered_map<int,int>::iterator jt = tr[f].nx.find(ch);
                if (jt != tr[f].nx.end()) break;
                f = tr[f].fail;
            }
            unordered_map<int,int>::iterator jt = tr[f].nx.find(ch);
            if (jt != tr[f].nx.end()) tr[u].fail = jt->second;
            else tr[u].fail = 0;
            q.push_back(u);
        }
    }

    // Scan target text symbols through the automaton.
    vector<int> tseq = encodeSeq(target, coder);
    int state = 0;
    for (size_t i = 0; i < tseq.size(); i++) {
        int ch = tseq[i];
        while (state) {
            if (tr[state].nx.find(ch) != tr[state].nx.end()) break;
            state = tr[state].fail;
        }
        unordered_map<int,int>::iterator it = tr[state].nx.find(ch);
        if (it != tr[state].nx.end()) state = it->second;
        else state = 0;
        tr[state].cnt++;
    }

    // Propagate counts along failure links, deepest first.
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int v = order[i];
        tr[tr[v].fail].cnt += tr[v].cnt;
    }

    for (int i = 0; i < m; i++) {
        int k = (int)pats[i].size();
        if (k == 1) {
            cout << n << "\n";
        } else if (k == 2) {
            cout << (n >= 2 ? n - 1 : 0) << "\n";
        } else {
            ll ans = tr[end1[i]].cnt;
            if (end2[i] != end1[i]) ans += tr[end2[i]].cnt;
            cout << ans << "\n";
        }
    }
    return 0;
}
