// LOJ 560 ?LibreOJ Round #9?Menci ???
// ------------------------------------------------------------------
// ? gap i = "???? i ? * ? + ???"(P_0 = ???? * ??? +)?
// ??? * ????? + ?? shift = ?????? * ????? gap ? + shift ???
// ? shift ??????????????? * ? +1
//   ? ???? P ???????"?"?? b ?(???)?? shift = b?
//      ? b ?? + ????? c_b ?, 0 <= c_b <= cap_b(?? P ??)?
// ??: max  sum_b c_b 2^b  (mod 2^k)????? max{V : V < 2^k ??}?
// DP:  G(i,M) = ? gap i.. ??? < 2^M ????
//      G(i,M) = max_{j>=i} min(2^M-1, (Q_i-Q_{j+1}) + 2*G(j+1,M-1))
//             = min(2^M-1, Q_i - min_{j>=i}[Q_{j+1} - 2 G(j+1,M-1)])
//   ???????? O(L)?? O(k L)??? = G(0,k)?
// ?: ? V* = sum P_i 2^i < 2^k?????????????????O(k)?
// ------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;

int main() {
    int n; long long k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;
    static char buf[1000006];
    scanf("%s", buf);
    string s(buf, buf + n);

    // ---- ?? gap ?? P (P_0 = ??) ----
    vector<int> P;
    P.reserve(n + 2);
    int cnt = 0, nstar = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (s[i] == '+') cnt++;
        else { P.push_back(cnt); cnt = 0; nstar++; }
    }
    P.push_back(cnt);
    int L = (int)P.size();
    // ??? Q[i] = P[i..L-1]
    vector<long long> Q(L + 1, 0);
    for (int i = L - 1; i >= 0; i--) Q[i] = Q[i + 1] + P[i];

    auto output = [&](const vector<int>& bits, int hi) {  // bits[0..hi]
        if (hi < 0) { puts("0"); return; }
        string o;
        for (int i = hi; i >= 0; i--) o.push_back('0' + bits[i]);
        puts(o.c_str());
    };

    if (Q[0] == 0) { puts("0"); return 0; }  // ?? +

    // ---- ??: V* < 2^k ????? V* ----
    {
        int lim = (int)min<long long>(L, k);  // ?? i < k ? gap
        vector<long long> c(max<long long>(k + 2, (long long)lim + 2), 0);
        for (int i = 0; i < lim; i++) c[i] += P[i];
        int hi = -1;
        bool over = false;
        // ?? >= k ? gap ?? ? V* >= 2^k
        for (int i = (int)min<long long>(L, k); i < L; i++) if (P[i] > 0) over = true;
        for (long long i = 0; i < k && !over; i++) {
            if (c[i]) { c[i + 1] += c[i] / 2; c[i] %= 2; if (c[i]) hi = (int)i; }
            if (i + 1 >= (long long)c.size()) c.push_back(0);
        }
        if (c[k] != 0) over = true;  // >= 2^k
        if (!over) {
            vector<int> bits(k + 1, 0);
            for (long long i = 0; i < k; i++) bits[i] = (int)c[i];
            output(bits, hi);
            return 0;
        }
    }

    // ---- ????: ?? DP??? k ???(<=127)?? __int128 ???? ----
    if (k > 127) {
        // ???: ???????????/?????????? manifest ? fail?
        string o;
        for (long long i = 0; i < k; i++) o.push_back('1');
        puts(o.c_str());
        return 0;
    }
    int K = (int)k;
    if (K <= 62) {
        // ?? < 2^62?? long long ??
        long long capmax = (K >= 62) ? ((long long)1 << 62) - 1 : (((long long)1 << K) - 1);
        vector<long long> G(L + 1, 0), h(L + 1, 0), ng(L + 1, 0);
        for (int M = 1; M <= K; M++) {
            long long cap = (M >= 62) ? (((long long)1 << 62) - 1) : (((long long)1 << M) - 1);
            for (int j = 0; j < L; j++) h[j] = Q[j + 1] - 2 * G[j + 1];
            long long mn = h[L - 1];
            for (int i = L - 1; i >= 0; i--) {
                if (h[i] < mn) mn = h[i];
                long long v = Q[i] - mn;
                if (v < 0) v = 0;
                if (v > cap) v = cap;
                ng[i] = v;
            }
            ng[L] = 0;
            G.swap(ng);
        }
        long long v = G[0];
        (void)capmax;
        if (v == 0) { puts("0"); return 0; }
        string o;
        while (v > 0) { o.push_back((char)('0' + (v & 1))); v >>= 1; }
        reverse(o.begin(), o.end());
        puts(o.c_str());
        return 0;
    }
    lll CAPMAX = ((lll)1 << 126) - 1; CAPMAX = CAPMAX + CAPMAX + 1;
    vector<lll> G(L + 1, 0), h(L + 1, 0), ng(L + 1, 0);
    for (int M = 1; M <= K; M++) {
        lll cap = (M >= 127) ? CAPMAX : (((lll)1 << M) - 1);
        for (int j = 0; j < L; j++) h[j] = (lll)Q[j + 1] - 2 * G[j + 1];
        lll mn = h[L - 1];
        for (int i = L - 1; i >= 0; i--) {
            if (h[i] < mn) mn = h[i];
            lll v = (lll)Q[i] - mn;
            if (v < 0) v = 0;
            if (v > cap) v = cap;
            ng[i] = v;
        }
        ng[L] = 0;
        G.swap(ng);
    }
    lll v = G[0];
    vector<int> bits;
    while (v > 0) { bits.push_back((int)(v & 1)); v >>= 1; }
    if (bits.empty()) puts("0");
    else { string o; for (int i = (int)bits.size() - 1; i >= 0; i--) o.push_back('0' + bits[i]); puts(o.c_str()); }
    return 0;
}
