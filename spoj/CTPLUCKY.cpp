#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 i128;
static const ull LIM = 1000000000000000001ULL; // 1e18 + 1 cap
static ull C[305][305];
static inline ull addCap(ull a, ull b, ull cap) {
    i128 s = (i128)a + b;
    return s >= (i128)cap ? cap : (ull)s;
}
static bool isLucky(long long x) {
    if (x <= 0) return false;
    while (x > 0) {
        int d = (int)(x % 10);
        if (d != 4 && d != 7) return false;
        x /= 10;
    }
    return true;
}
static int Lcur, Hcur, mirEnd;
static bool oddCur;
// count completions: next half index pos, f4 fours among already fixed mirrored positions, centerVal -1 if pending/not applicable
static ull countWays(int pos, int f4, int centerVal) {
    int rem = mirEnd - pos;
    if (rem < 0) rem = 0;
    ull total = 0;
    bool centerPending = oddCur && (pos <= Hcur - 1) && (centerVal == -1);
    for (int a = 0; a <= rem; ++a) {
        ull comb = C[rem][a];
        if (comb == 0) continue;
        if (oddCur) {
            if (centerPending) {
                for (int c = 0; c <= 1; ++c) {
                    int full4 = 2 * (f4 + a) + c;
                    int full7 = Lcur - full4;
                    if (isLucky(full4) || isLucky(full7)) total = addCap(total, comb, LIM);
                }
            } else {
                int c = (centerVal < 0 ? 0 : centerVal);
                int full4 = 2 * (f4 + a) + c;
                int full7 = Lcur - full4;
                if (isLucky(full4) || isLucky(full7)) total = addCap(total, comb, LIM);
            }
        } else {
            int full4 = 2 * (f4 + a);
            int full7 = Lcur - full4;
            if (isLucky(full4) || isLucky(full7)) total = addCap(total, comb, LIM);
        }
        if (total >= LIM) return LIM;
    }
    return total;
}
static string kthPal(ull k) {
    vector<int> lengths;
    queue<int> q;
    q.push(4); q.push(7);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        if (x > 10000) continue;
        lengths.push_back(x);
        if (x <= 1000) { q.push(x * 10 + 4); q.push(x * 10 + 7); }
    }
    sort(lengths.begin(), lengths.end());
    int L = -1;
    for (int cand : lengths) {
        Lcur = cand; oddCur = (Lcur & 1); Hcur = (Lcur + 1) / 2; mirEnd = oddCur ? Hcur - 1 : Hcur;
        int dummyCenter = oddCur ? -1 : 0;
        ull cnt = countWays(0, 0, dummyCenter);
        if (k > cnt) k -= cnt;
        else { L = cand; break; }
    }
    if (L < 0) return "";
    oddCur = (L & 1); Hcur = (L + 1) / 2; mirEnd = oddCur ? Hcur - 1 : Hcur;
    string half;
    half.reserve(Hcur);
    int f4 = 0;
    int centerVal = oddCur ? -1 : 0;
    for (int pos = 0; pos < Hcur; ++pos) {
        if (oddCur && pos == Hcur - 1) {
            ull w4 = countWays(Hcur, f4, 1);
            if (k <= w4) { half.push_back('4'); centerVal = 1; }
            else { k -= w4; half.push_back('7'); centerVal = 0; }
        } else {
            int d = oddCur ? -1 : 0;
            ull w4 = countWays(pos + 1, f4 + 1, d);
            if (k <= w4) { half.push_back('4'); ++f4; }
            else { k -= w4; half.push_back('7'); }
        }
    }
    string full = half;
    if (oddCur) {
        for (int i = Hcur - 2; i >= 0; --i) full.push_back(half[i]);
    } else {
        for (int i = Hcur - 1; i >= 0; --i) full.push_back(half[i]);
    }
    return full;
}
int main() {
    for (int n = 0; n <= 300; ++n) {
        C[n][0] = C[n][n] = 1;
        for (int k = 1; k < n; ++k) C[n][k] = addCap(C[n-1][k-1], C[n-1][k], LIM);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        ull k;
        scanf("%llu", &k);
        string s = kthPal(k);
        out += "Query #" + to_string(tc) + ": " + s + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
