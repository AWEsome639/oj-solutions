#include <bits/stdc++.h>
using namespace std;

static string u128_to_string(unsigned __int128 v) {
    if (v == 0) return "0";
    string s;
    while (v > 0) {
        s.push_back('0' + (int)(v % 10));
        v /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        int a0 = (int)sqrt((double)n);
        // ensure a0^2 <= n < (a0+1)^2
        while ((a0 + 1) * (a0 + 1) <= n) a0++;
        while (a0 * a0 > n) a0--;

        vector<int> period;
        int m = 0, d = 1, a = a0;
        do {
            m = d * a - m;
            d = (n - m * m) / d;
            a = (a0 + m) / d;
            period.push_back(a);
        } while (a != 2 * a0);

        int L = (int)period.size();
        int Nterms = (L % 2 == 0) ? L : 2 * L;

        unsigned __int128 P2 = 0, P1 = 1;
        unsigned __int128 Q2 = 1, Q1 = 0;

        for (int i = 0; i < Nterms; i++) {
            int ai;
            if (i == 0) ai = a0;
            else ai = period[(i - 1) % L];

            unsigned __int128 P = (unsigned __int128)ai * P1 + P2;
            unsigned __int128 Q = (unsigned __int128)ai * Q1 + Q2;

            P2 = P1;
            P1 = P;
            Q2 = Q1;
            Q1 = Q;
        }

        cout << u128_to_string(P1) << " " << u128_to_string(Q1) << "\n";
    }

    return 0;
}
