#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int MAXL = 90;
static ull cnt[MAXL + 1][2];
static void printULL(ull x) { printf("%llu", x); }
int main() {
    cnt[0][0] = cnt[0][1] = 1;
    for (int m = 1; m <= MAXL; ++m) {
        cnt[m][1] = cnt[m - 1][0];
        cnt[m][0] = cnt[m - 1][0] + cnt[m - 1][1];
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        string s;
        cin >> s;
        int L = s.size();
        unsigned __int128 shorter = 0;
        for (int l = 1; l < L; ++l) {
            if (l == 1) shorter += 1;
            else shorter += cnt[l - 2][0];
        }
        unsigned __int128 less = 0;
        for (int i = 1; i < L; ++i) {
            if (s[i] == '1') {
                int rem = L - 1 - i;
                less += cnt[rem][0]; // put 0 here instead
            } else {
            }
        }
        unsigned __int128 rank = shorter + 1 + less;
        out += "Case " + to_string(tc) + ": ";
        char buf[50]; int idx = 0;
        if (rank == 0) buf[idx++] = '0';
        while (rank > 0) { buf[idx++] = char('0' + (int)(rank % 10)); rank /= 10; }
        for (int j = idx - 1; j >= 0; --j) out.push_back(buf[j]);
        out.push_back('\n');
    }
    printf("%s", out.c_str());
    return 0;
}
