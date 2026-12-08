// LOJ 518 「LibreOJ β Round #2」数论只会 GCD
// 答案 = Σ_v (C - Π_i T_i(v))，C = Π_i len_i(len_i+1)/2，T_i(v)=序列 i 中不含 v 的子串数。
// T_i(v) 只用 v 在 i 中的出现位置间的空隙和计算，按 (v,i) 维护出现位置集合即可增量更新。
// 模数 19260817 是质数且 > 1e5，故 L_i 非零可求逆；T_i(v) 可能模 0，用零因子计数处理。
#include <cstdio>
#include <cstring>
#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm>
using namespace std;
typedef long long ll;

static const ll P = 19260817;

static inline ll pw(ll a, ll b) {
    ll r = 1 % P; a %= P;
    while (b) { if (b & 1) r = r * a % P; a = a * a % P; b >>= 1; }
    return r;
}
static inline ll invM(ll a) { return pw(a, P - 2); }
static inline ll f2(ll L) { return (L * (L + 1) / 2) % P; }     // 模意义
static inline ll fExact(ll L) { return L * (L + 1) / 2; }        // 精确值 (<=5e9)

// ---------- 快速读入 ----------
static char buf[1 << 25];
static int bufLen = 0, bufPos = 0;
static inline int readInt() {
    while (bufPos < bufLen && (buf[bufPos] < '0' || buf[bufPos] > '9') && buf[bufPos] != '-') bufPos++;
    int sgn = 1;
    if (bufPos < bufLen && buf[bufPos] == '-') { sgn = -1; bufPos++; }
    int x = 0;
    while (bufPos < bufLen && buf[bufPos] >= '0' && buf[bufPos] <= '9') { x = x * 10 + (buf[bufPos] - '0'); bufPos++; }
    return x * sgn;
}

int main() {
    bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
    int n = readInt(), m = readInt();
    vector<int> lenA(n);
    ll total = 0;
    for (int i = 0; i < n; i++) { lenA[i] = readInt(); total += lenA[i]; }
    vector<int> seqFlat((size_t)total);
    vector<int> start(n + 1, 0);
    for (int i = 0; i < n; i++) start[i + 1] = start[i] + lenA[i];
    vector<int> rawVals;
    rawVals.reserve(total + m);
    for (ll i = 0; i < total; i++) { int v = readInt(); seqFlat[i] = v; rawVals.push_back(v); }
    vector<int> qx(m), qy(m), qz(m);
    for (int i = 0; i < m; i++) {
        qx[i] = readInt(); qy[i] = readInt(); qz[i] = readInt();
        rawVals.push_back(qz[i]);
    }
    // 离散化
    vector<int> vals = rawVals;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int V = (int)vals.size();
    auto comp = [&](int x) { return (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin()); };
    for (ll i = 0; i < total; i++) seqFlat[i] = comp(seqFlat[i]);
    for (int i = 0; i < m; i++) qz[i] = comp(qz[i]);

    // 每个序列的 L 与逆
    vector<ll> Lx(n), invLx(n);
    ll C = 1 % P;
    for (int i = 0; i < n; i++) {
        Lx[i] = f2(lenA[i]);
        C = C * Lx[i] % P;
        invLx[i] = invM(Lx[i]);
    }
    // 每个值的状态
    vector<ll> prodT(V, 1 % P), prodInvL(V, 1 % P), term(V, 0);
    vector<int> cntZero(V, 0), cntSeq(V, 0);
    vector<char> present(V, 0);
    ll sumTerm = 0;
    int D = 0;
    const ll Cm = C;

    // (v,x) -> slot
    unordered_map<long long, int> slot;
    slot.reserve(4096);
    vector<set<int> > occSet;
    vector<ll> occT;
    occSet.reserve(4096); occT.reserve(4096);

    auto mulFactor = [&](int v, ll t) {
        if (t % P == 0) cntZero[v]++;
        else prodT[v] = prodT[v] * t % P;
    };
    auto divFactor = [&](int v, ll t) {
        if (t % P == 0) cntZero[v]--;
        else prodT[v] = prodT[v] * invM(t) % P;
    };
    auto refresh = [&](int v) {
        bool np = cntSeq[v] > 0;
        ll base = cntZero[v] ? 0 : prodT[v];
        ll nt = base % P * Cm % P * prodInvL[v] % P;
        if (present[v] && np) {
            sumTerm = (sumTerm - term[v] + nt) % P;
            term[v] = nt;
        } else if (present[v] && !np) {
            sumTerm = (sumTerm - term[v]) % P;
            D--;
            present[v] = 0;
            term[v] = Cm;
        } else if (!present[v] && np) {
            D++;
            sumTerm = (sumTerm + nt) % P;
            term[v] = nt;
            present[v] = 1;
        }
        sumTerm %= P;
        if (sumTerm < 0) sumTerm += P;
    };
    // 初始化：按序列分组
    for (int x = 0; x < n; x++) {
        int st = start[x], en = start[x + 1];
        // 该序列内值 -> 位置集合
        vector<pair<int, int> > items;
        items.reserve(en - st);
        for (int y = st; y < en; y++) items.push_back(make_pair(seqFlat[y], y - st));
        sort(items.begin(), items.end());
        size_t p = 0;
        while (p < items.size()) {
            size_t q = p;
            while (q < items.size() && items[q].first == items[p].first) q++;
            int v = items[p].first;
            long long key = (long long)v * n + x;
            int sid = (int)occSet.size();
            slot[key] = sid;
            occSet.push_back(set<int>());
            ll T = 0;
            int last = -1;
            for (size_t i = p; i < q; i++) {
                int pos = items[i].second;
                occSet[sid].insert(pos);
                T += fExact(pos - last - 1);
                last = pos;
            }
            T += fExact(lenA[x] - last - 1);
            occT.push_back(T);
            cntSeq[v]++;
            prodInvL[v] = prodInvL[v] * invLx[x] % P;
            mulFactor(v, T);
            p = q;
        }
    }
    for (int v = 0; v < V; v++) {
        if (cntSeq[v] > 0) {
            ll nt = (cntZero[v] ? 0 : prodT[v]) % P * Cm % P * prodInvL[v] % P;
            term[v] = nt;
            present[v] = 1;
            D++;
            sumTerm += nt;
        } else term[v] = Cm;
    }
    sumTerm %= P;

    auto outAns = [&]() {
        ll ans = ((Cm * D % P) - sumTerm + P) % P;
        printf("%lld\n", ans);
    };
    outAns();

    // 删除 (v,x) 中位置 y 的一次出现
    auto removeOcc = [&](int v, int x, int y) {
        long long key = (long long)v * n + x;
        int sid = slot[key];
        set<int> &s = occSet[sid];
        ll &T = occT[sid];
        divFactor(v, T);
        int a = -1, b = lenA[x];
        set<int>::iterator it = s.find(y);
        if (it != s.begin()) { set<int>::iterator jt = it; --jt; a = *jt; }
        set<int>::iterator kt = it; ++kt;
        if (kt != s.end()) b = *kt;
        T = T - fExact(y - a - 1) - fExact(b - y - 1) + fExact(b - a - 1);
        s.erase(it);
        if (s.empty()) {
            cntSeq[v]--;
            prodInvL[v] = prodInvL[v] * Lx[x] % P;  // 撤销 inv(L_x)
            slot.erase(key);
        } else {
            mulFactor(v, T);
        }
        refresh(v);
    };
    // 在 (v,x) 加入位置 y
    auto addOcc = [&](int v, int x, int y) {
        long long key = (long long)v * n + x;
        int sid;
        unordered_map<long long, int>::iterator it2 = slot.find(key);
        if (it2 == slot.end()) {
            sid = (int)occSet.size();
            slot[key] = sid;
            occSet.push_back(set<int>());
            occT.push_back(fExact(lenA[x]));  // 不含 v 时整条序列全避开
            cntSeq[v]++;
            prodInvL[v] = prodInvL[v] * invLx[x] % P;
        } else {
            sid = it2->second;
            divFactor(v, occT[sid]);
        }
        set<int> &s = occSet[sid];
        ll &T = occT[sid];
        int a = -1, b = lenA[x];
        set<int>::iterator it = s.lower_bound(y);
        if (it != s.end()) b = *it;
        if (it != s.begin()) { set<int>::iterator jt = it; --jt; a = *jt; }
        T = T - fExact(b - a - 1) + fExact(y - a - 1) + fExact(b - y - 1);
        s.insert(y);
        mulFactor(v, T);
        refresh(v);
    };

    for (int i = 0; i < m; i++) {
        int x = qx[i] - 1, y = qy[i] - 1, nv = qz[i];
        int old = seqFlat[start[x] + y];
        if (old != nv) {
            removeOcc(old, x, y);
            addOcc(nv, x, y);
            seqFlat[start[x] + y] = nv;
        }
        outAns();
    }
    return 0;
}
