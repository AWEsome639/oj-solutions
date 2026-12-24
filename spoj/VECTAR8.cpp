#include <bits/stdc++.h>
using namespace std;
int main() {
    const int LIM = 1000000;
    vector<bool> comp(LIM + 1, false);
    comp[0] = comp[1] = true;
    for (int i = 2; (long long)i * i <= LIM; ++i)
        if (!comp[i])
            for (long long j = (long long)i * i; j <= LIM; j += i) comp[(int)j] = true;
    vector<int> pref(LIM + 1, 0);
    for (int p = 2; p <= LIM; ++p) {
        bool good = false;
        if (!comp[p]) {
            string s = to_string(p);
            good = true;
            for (int i = 0; i < (int)s.size(); ++i) {
                if (s[i] == '0') { good = false; break; }
                int q = 0;
                for (int j = i; j < (int)s.size(); ++j) q = q * 10 + (s[j] - '0');
                if (comp[q]) { good = false; break; }
            }
        }
        pref[p] = pref[p - 1] + (good ? 1 : 0);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        out += to_string(pref[N]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
