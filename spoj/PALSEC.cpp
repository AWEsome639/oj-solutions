#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int n;
vector<string> x, y;
unordered_map<unsigned long long, ll> memo;

inline char getChar(int idx, int choice, int off, int side) {
    // side 0: normal word, side 1: reversed word
    const string &s = (choice == 0) ? x[idx] : y[idx];
    if (side == 0) return s[off];
    else return s[(int)s.size() - 1 - off];
}

inline bool isPalSuffix(int idx, int choice, int off, int side) {
    const string &s = (choice == 0) ? x[idx] : y[idx];
    int len = (int)s.size() - off;
    if (len <= 1) return true;
    if (side == 0) {
        for (int i = 0; i < len / 2; ++i) {
            if (s[off + i] != s[off + len - 1 - i]) return false;
        }
    } else {
        // remaining right buffer is reverse of prefix s[0..len-1]
        for (int i = 0; i < len / 2; ++i) {
            if (s[i] != s[len - 1 - i]) return false;
        }
    }
    return true;
}

inline bool isPalWord(int idx, int choice) {
    const string &s = (choice == 0) ? x[idx] : y[idx];
    int len = (int)s.size();
    for (int i = 0; i < len / 2; ++i) {
        if (s[i] != s[len - 1 - i]) return false;
    }
    return true;
}

unsigned long long pack(int l, int r, int side, int choice, int off) {
    // l: 0..n, r: -1..n-1 -> shift by 1
    unsigned long long key = 0;
    key |= (unsigned long long)l;
    key |= (unsigned long long)(r + 1) << 6;
    key |= (unsigned long long)side << 12;
    key |= (unsigned long long)choice << 14;
    key |= (unsigned long long)off << 16;
    return key;
}

ll solve(int l, int r, int side, int choice, int off);
ll solveRaw(int l, int r, int side, int choice, int off) {
    if (l > r) {
        if (side == 0) return 1;
        // pending buffer must be palindrome
        if (side == 1) {
            // pending left buffer: suffix of word at l-1, choice, off
            return isPalSuffix(l - 1, choice, off, 0) ? 1 : 0;
        } else {
            // pending right buffer: reversed suffix of word at r+1, choice, off
            return isPalSuffix(r + 1, choice, off, 1) ? 1 : 0;
        }
    }
    if (side == 0) {
        if (l == r) {
            ll res = 0;
            if (isPalWord(l, 0)) res++;
            if (isPalWord(l, 1)) res++;
            return res;
        }
        ll res = 0;
        for (int c = 0; c < 2; ++c) {
            res += solve(l + 1, r, 1, c, 0);
        }
        return res;
    }
    if (side == 1) {
        // pending left buffer B from word l-1, choice, off
        const string &B = (choice == 0) ? x[l - 1] : y[l - 1];
        int Boff = off;
        int Blen = (int)B.size() - Boff;
        ll res = 0;
        for (int cR = 0; cR < 2; ++cR) {
            const string &R = (cR == 0) ? x[r] : y[r];
            int Rlen = (int)R.size();
            // compare B forward with R reversed
            int i = 0;
            int j = Rlen - 1;
            bool ok = true;
            while (i < Blen && j >= 0) {
                if (B[Boff + i] != R[j]) { ok = false; break; }
                i++; j--;
            }
            if (!ok) continue;
            int matched = i; // matched chars from B
            int matchedR = Rlen - 1 - j; // matched chars from R
            if (matched == Blen && matchedR == Rlen) {
                // both fully consumed
                res += solve(l, r - 1, 0, 0, 0);
            } else if (matched == Blen) {
                // B fully consumed, R has remaining prefix (from 0 to j)
                // pending right buffer: reversed suffix of R starting at offset matchedR
                // i.e. reading R from index 0..j reversed? Actually we need reversed suffix of R starting at offset matchedR
                // offset in reversed R = matchedR
                res += solve(l, r - 1, 2, cR, matchedR);
            } else {
                // R fully consumed, B has remaining suffix
                res += solve(l, r - 1, 1, choice, Boff + matchedR);
            }
        }
        return res;
    }
    // side == 2
    // pending right buffer B from word r+1, choice, off (reversed suffix)
    const string &B = (choice == 0) ? x[r + 1] : y[r + 1];
    int Boff = off;
    int Blen = (int)B.size() - Boff;
    ll res = 0;
    for (int cL = 0; cL < 2; ++cL) {
        const string &L = (cL == 0) ? x[l] : y[l];
        int Llen = (int)L.size();
        // compare L forward with B forward (B is reversed suffix, so compare L[i] with B[Boff+i])
        int i = 0;
        int j = 0;
        bool ok = true;
        while (i < Llen && j < Blen) {
            if (L[i] != B[(int)B.size() - 1 - (Boff + j)]) { ok = false; break; }
            i++; j++;
        }
        if (!ok) continue;
        int matchedL = i;
        int matchedB = j;
        if (matchedL == Llen && matchedB == Blen) {
            res += solve(l + 1, r, 0, 0, 0);
        } else if (matchedL == Llen) {
            // L fully consumed, B has remaining
            res += solve(l + 1, r, 2, choice, Boff + matchedB);
        } else {
            // B fully consumed, L has remaining suffix
            res += solve(l + 1, r, 1, cL, matchedB);
        }
    }
    return res;
}

ll solve(int l, int r, int side, int choice, int off) {
    unsigned long long key = pack(l, r, side, choice, off);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;
    ll res = solveRaw(l, r, side, choice, off);
    memo[key] = res;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        x.resize(n);
        y.resize(n);
        for (int i = 0; i < n; ++i) cin >> x[i];
        for (int i = 0; i < n; ++i) cin >> y[i];
        memo.clear();
        ll ans = solve(0, n - 1, 0, 0, 0);
        cout << ans << "\n";
    }
    return 0;
}
