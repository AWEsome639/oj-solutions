#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 u128;
static string normStr(string s) {
    size_t p = s.find_first_not_of('0');
    if (p == string::npos) return "0";
    return s.substr(p);
}
static int cmpBig(const string &a, const string &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}
static string subBig(const string &a, const string &b) {
    string res = a;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, borrow = 0;
    while (i >= 0) {
        int v = (a[i] - '0') - borrow - (j >= 0 ? (b[j] - '0') : 0);
        if (v < 0) { v += 10; borrow = 1; } else borrow = 0;
        res[i] = char('0' + v);
        --i; --j;
    }
    return normStr(res);
}
static string mul10Big(const string &a) {
    if (a == "0") return "0";
    return a + "0";
}
static string mul10Add(const string &a, int d) {
    if (a == "0") return d == 0 ? "0" : string(1, char('0' + d));
    return a + char('0' + d);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve(1500000);
    while (T--) {
        string sa, sb;
        cin >> sa >> sb;
        string a = normStr(sa), b = normStr(sb);
        if (b == "0") {
            out += "Invalid Input!!!\n";
            continue;
        }
        bool smallB = false;
        u64 bv = 0;
        if (b.size() <= 19) {
            u128 tmp = 0;
            for (char c : b) tmp = tmp * 10 + (u128)(c - '0');
            if (tmp <= (u128)18446744073709551615ULL) {
                smallB = true;
                bv = (u64)tmp;
            }
        }
        if (smallB) {
            string qstr;
            qstr.reserve(a.size());
            u128 rem = 0;
            bool started = false;
            for (char c : a) {
                rem = rem * 10 + (u128)(c - '0');
                u64 qd = (u64)(rem / (u128)bv);
                rem %= (u128)bv;
                if (qd != 0 || started) {
                    qstr.push_back(char('0' + qd));
                    started = true;
                }
            }
            if (!started) qstr = "0";
            if (rem == 0) {
                out += qstr + ".0\n";
            } else {
                string frac;
                unordered_map<u64,int> seen;
                bool finite = false;
                size_t cycleStart = 0;
                u64 cur = (u64)rem;
                while (true) {
                    auto it = seen.find(cur);
                    if (it != seen.end()) { cycleStart = (size_t)it->second; break; }
                    seen[cur] = (int)frac.size();
                    u128 val = (u128)cur * 10;
                    u64 qd = (u64)(val / (u128)bv);
                    cur = (u64)(val % (u128)bv);
                    frac.push_back(char('0' + qd));
                    if (cur == 0) { finite = true; break; }
                }
                out += qstr;
                out.push_back('.');
                if (finite) {
                    out += frac;
                } else {
                    out.append(frac, 0, cycleStart);
                    out.push_back('(');
                    out.append(frac, cycleStart, string::npos);
                    out.push_back(')');
                }
                out.push_back('\n');
            }
        } else {
            string qstr;
            string rem = "0";
            for (char c : a) {
                rem = mul10Add(rem, c - '0');
                int qd = 0;
                while (cmpBig(rem, b) >= 0) {
                    rem = subBig(rem, b);
                    ++qd;
                }
                if (qd != 0 || !qstr.empty()) qstr.push_back(char('0' + qd));
            }
            if (qstr.empty()) qstr = "0";
            if (rem == "0") {
                out += qstr + ".0\n";
            } else {
                string frac;
                unordered_map<string,int> seen;
                bool finite = false;
                size_t cycleStart = 0;
                while (true) {
                    auto it = seen.find(rem);
                    if (it != seen.end()) { cycleStart = (size_t)it->second; break; }
                    seen[rem] = (int)frac.size();
                    rem = mul10Big(rem);
                    int qd = 0;
                    while (cmpBig(rem, b) >= 0) {
                        rem = subBig(rem, b);
                        ++qd;
                    }
                    frac.push_back(char('0' + qd));
                    if (rem == "0") { finite = true; break; }
                }
                out += qstr;
                out.push_back('.');
                if (finite) {
                    out += frac;
                } else {
                    out.append(frac, 0, cycleStart);
                    out.push_back('(');
                    out.append(frac, cycleStart, string::npos);
                    out.push_back(')');
                }
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
