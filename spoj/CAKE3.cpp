#include <bits/stdc++.h>
using namespace std;
struct BigInt {
    vector<int> d;
    BigInt() { d.push_back(0); }
    BigInt(long long x) { if (x == 0) d.push_back(0); while (x > 0) { d.push_back(x % 1000000000); x /= 1000000000; } }
    void add(const BigInt &o) {
        int carry = 0;
        size_t n = max(d.size(), o.d.size());
        for (size_t i = 0; i < n || carry; ++i) {
            if (i == d.size()) d.push_back(0);
            long long cur = (long long)d[i] + carry;
            if (i < o.d.size()) cur += o.d[i];
            d[i] = cur % 1000000000;
            carry = cur / 1000000000;
        }
    }
    string str() const {
        string s = to_string(d.back());
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            string t = to_string(d[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }
};
int W, H;
static inline int forbidBit(int a, int b) {
    if (a > b) swap(a, b);
    return a * 6 + b;
}
static inline bool isForb(unsigned long long mask, int a, int b) {
    if (a == 0 || b == 0 || a == b) return false;
    return (mask >> forbidBit(a, b)) & 1ULL;
}
static inline void setForb(unsigned long long &mask, int a, int b) {
    if (a == 0 || b == 0 || a == b) return;
    mask |= (1ULL << forbidBit(a, b));
}
static inline void clearForbWith(unsigned long long &mask, int a) {
    for (int x = 1; x <= W + 1; ++x) {
        if (x == a) continue;
        mask &= ~(1ULL << forbidBit(a, x));
    }
}
int encodeLab(const vector<int> &lab) {
    int code = 0;
    for (int i = 0; i < W; ++i) code = code * (W + 1) + lab[i];
    return code;
}
void decodeLab(int code, vector<int> &lab) {
    for (int i = W - 1; i >= 0; --i) { lab[i] = code % (W + 1); code /= (W + 1); }
}
unsigned long long makeKey(const vector<int> &lab, unsigned long long forbidMask) {
    return ((unsigned long long)encodeLab(lab) << 42) | forbidMask;
}
void addState(unordered_map<unsigned long long, BigInt> &ndp, const vector<int> &lab, unsigned long long forbidMask, const BigInt &val) {
    int mp[10] = {0};
    int nxt = 1;
    vector<int> nl(W, 0);
    for (int i = 0; i < W; ++i) {
        if (lab[i] == 0) { nl[i] = 0; continue; }
        if (mp[lab[i]] == 0) mp[lab[i]] = nxt++;
        nl[i] = mp[lab[i]];
    }
    unsigned long long nf = 0;
    for (int a = 1; a <= W + 1; ++a) {
        if (mp[a] == 0) continue;
        for (int b = a + 1; b <= W + 1; ++b) {
            if (mp[b] == 0) continue;
            if (isForb(forbidMask, a, b)) setForb(nf, mp[a], mp[b]);
        }
    }
    unsigned long long key = makeKey(nl, nf);
    ndp[key].add(val);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        W = min(N, M);
        H = max(N, M);
        unordered_map<unsigned long long, BigInt> dp, ndp;
        vector<int> start(W, 0);
        dp[makeKey(start, 0)] = BigInt(1);
        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                ndp.clear();
                ndp.reserve(dp.size() * 4 + 16);
                for (auto &kv : dp) {
                    unsigned long long key = kv.first;
                    const BigInt &val = kv.second;
                    int labCode = (int)(key >> 42);
                    unsigned long long forbidMask = key & ((1ULL << 42) - 1);
                    vector<int> lab(W);
                    decodeLab(labCode, lab);
                    int up = (r > 0) ? lab[c] : 0;
                    int left = (c > 0) ? lab[c - 1] : 0;
                    int maxlab = 0;
                    for (int x : lab) maxlab = max(maxlab, x);
                    // option: start new component
                    {
                        vector<int> nl = lab;
                        unsigned long long nf = forbidMask;
                        int nn = maxlab + 1;
                        nl[c] = nn;
                        if (up > 0) setForb(nf, nn, up);
                        if (left > 0) setForb(nf, nn, left);
                        addState(ndp, nl, nf, val);
                    }
                    // option: join up component (if up exists) -- if left==up this is the unique join-same option
                    if (up > 0) {
                        vector<int> nl = lab;
                        unsigned long long nf = forbidMask;
                        nl[c] = up;
                        if (left > 0 && left != up) setForb(nf, up, left);
                        addState(ndp, nl, nf, val);
                    }
                    // option: join left only (if left exists and differs from up)
                    if (left > 0 && left != up) {
                        vector<int> nl = lab;
                        unsigned long long nf = forbidMask;
                        nl[c] = left;
                        if (up > 0) setForb(nf, left, up);
                        addState(ndp, nl, nf, val);
                    }
                    // option: merge both up and left (if both exist, differ, and not forbidden)
                    if (up > 0 && left > 0 && up != left && !isForb(forbidMask, up, left)) {
                        vector<int> nl = lab;
                        unsigned long long nf = forbidMask;
                        for (int i = 0; i < W; ++i) if (nl[i] == left) nl[i] = up;
                        nl[c] = up;
                        bool newForb[10] = {false};
                        for (int x = 1; x <= W + 1; ++x) {
                            if (x == up || x == left) continue;
                            if (isForb(nf, up, x) || isForb(nf, left, x)) newForb[x] = true;
                        }
                        clearForbWith(nf, up);
                        clearForbWith(nf, left);
                        nf &= ~(1ULL << forbidBit(up, left));
                        for (int x = 1; x <= W + 1; ++x) if (newForb[x]) setForb(nf, up, x);
                        addState(ndp, nl, nf, val);
                    }
                }
                dp.swap(ndp);
            }
        }
        BigInt ans;
        for (auto &kv : dp) ans.add(kv.second);
        cout << ans.str() << "\n";
    }
    return 0;
}
