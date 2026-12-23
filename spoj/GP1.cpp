#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
typedef __int128 i128;
static u128 parse128(const string &s) {
    u128 v = 0;
    for (char c : s) if (c >= '0' && c <= '9') v = v * 10 + (u128)(c - '0');
    return v;
}
static string toString128(u128 v) {
    if (v == 0) return "0";
    string s;
    while (v > 0) { int d = (int)(v % 10); s.push_back(char('0' + d)); v /= 10; }
    reverse(s.begin(), s.end());
    return s;
}
static u128 powCap(u128 b, int e, u128 cap) {
    u128 res = 1;
    for (int i = 0; i < e; ++i) {
        if (b != 0 && res > cap / b) return cap + 1;
        res *= b;
        if (res > cap) return cap + 1;
    }
    return res;
}
static bool rootExact(u128 H, int e, u128 &root) {
    u128 lo = 2, hi = H;
    while (lo <= hi) {
        u128 mid = (lo + hi) / 2;
        u128 val = powCap(mid, e, H);
        if (val == H) { root = mid; return true; }
        if (val < H) lo = mid + 1;
        else hi = mid - 1;
    }
    return false;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        string sa, sb, ss;
        cin >> sa >> sb >> ss;
        u128 a3 = parse128(sa), L = parse128(sb), S = parse128(ss);
        bool solved = false;
        // ratio r = 1
        if (a3 > 0 && L == a3) {
            u128 mm = S / a3;
            if (mm >= 1 && mm <= (u128)18446744073709551615ULL) {
                unsigned long long m = (unsigned long long)mm;
                out += toString128(mm);
                out.push_back('\n');
                string tok = toString128(a3);
                for (unsigned long long i = 0; i < m; ++i) {
                    if (i) out.push_back(' ');
                    out += tok;
                }
                out.push_back('\n');
                solved = true;
            }
        }
        // positive ratio r >= 2
        if (!solved && a3 > 0 && L > a3 && L % a3 == 0) {
            u128 H = L / a3;
            for (int e = 1; e <= 64 && !solved; ++e) {
                if (powCap(2, e, H) > H) break;
                u128 r;
                if (!rootExact(H, e, r)) continue;
                if (r < 2) continue;
                u128 r2 = powCap(r, 2, a3);
                if (r2 > a3 || r2 == 0 || a3 % r2 != 0) continue;
                u128 a1 = a3 / r2;
                int m = e + 5;
                vector<u128> terms;
                u128 term = a1, sum = 0;
                bool ok = true;
                for (int i = 0; i < m; ++i) {
                    terms.push_back(term);
                    if (sum > S || term > S - sum) { ok = false; break; }
                    sum += term;
                    if (i + 1 < m) {
                        if (term != 0 && r > S / term) { ok = false; break; }
                        term *= r;
                    }
                }
                if (ok && sum == S) {
                    out += to_string(m);
                    out.push_back('\n');
                    for (int i = 0; i < m; ++i) {
                        if (i) out.push_back(' ');
                        out += toString128(terms[i]);
                    }
                    out.push_back('\n');
                    solved = true;
                }
            }
        }
        // negative ratio r = -R, R >= 2: n = e+5 must be odd, so e is even
        if (!solved && a3 > 0 && L > a3 && L % a3 == 0) {
            u128 H = L / a3;
            for (int e = 2; e <= 64 && !solved; e += 2) {
                if (powCap(2, e, H) > H) break;
                u128 R;
                if (!rootExact(H, e, R)) continue;
                if (R < 2) continue;
                u128 r2 = powCap(R, 2, a3);
                if (r2 > a3 || r2 == 0 || a3 % r2 != 0) continue;
                u128 a1 = a3 / r2;
                int m = e + 5;
                vector<u128> mags;
                u128 mag = a1;
                i128 sum = 0;
                bool ok = true;
                for (int i = 0; i < m; ++i) {
                    if (mag >= ((u128)1 << 126)) { ok = false; break; }
                    mags.push_back(mag);
                    if (i % 2 == 0) sum += (i128)mag;
                    else sum -= (i128)mag;
                    if (i + 1 < m) {
                        if (R != 0 && mag > ((u128)1 << 126) / R) { ok = false; break; }
                        mag *= R;
                    }
                }
                if (ok && sum == (i128)S) {
                    out += to_string(m);
                    out.push_back('\n');
                    for (int i = 0; i < m; ++i) {
                        if (i) out.push_back(' ');
                        if (i % 2 == 1) out.push_back('-');
                        out += toString128(mags[i]);
                    }
                    out.push_back('\n');
                    solved = true;
                }
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
