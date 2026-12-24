#include <bits/stdc++.h>
using namespace std;
int main() {
    const int MAXV = 100000;
    vector<bool> prime(MAXV + 1, true);
    prime[0] = prime[1] = false;
    for (int i = 2; i * i <= MAXV; ++i)
        if (prime[i]) for (int j = i * i; j <= MAXV; j += i) prime[j] = false;
    vector<int> pref(MAXV + 1, 0);
    for (int n = 1; n <= MAXV; ++n) {
        string s = to_string(n);
        int L = s.size();
        bool good = true;
        for (int mask = 1; mask < (1 << L) && good; ++mask) {
            int v = 0;
            for (int i = 0; i < L; ++i)
                if (mask & (1 << i)) v = v * 10 + (s[i] - '0');
            if (v <= MAXV && prime[v]) good = false;
        }
        pref[n] = pref[n - 1] + (good ? 1 : 0);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out; out.reserve(T * 8);
    while (T--) {
        int A, B;
        scanf("%d %d", &A, &B);
        if (A > B) swap(A, B);
        out += to_string(pref[B] - pref[A - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
