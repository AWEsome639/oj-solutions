#include <bits/stdc++.h>
using namespace std;
int main() {
    int K;
    string S;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> K) {
        if (K == -1) break;
        cin >> S;
        int n = (int)S.size();
        vector<int> d(n + 1), nd(n + 1);
        for (int i = 0; i <= n; ++i) d[i] = i;
        string pref;
        while (true) {
            if (d[n] <= K) break;
            for (char c = 'a'; c <= 'z'; ++c) {
                nd[0] = d[0] + 1;
                int mn = nd[0];
                for (int i = 1; i <= n; ++i) {
                    int v1 = d[i] + 1;
                    int v2 = nd[i - 1] + 1;
                    int v3 = d[i - 1] + (S[i - 1] != c);
                    int v = min(v1, min(v2, v3));
                    nd[i] = v;
                    if (v < mn) mn = v;
                }
                if (mn <= K) {
                    pref.push_back(c);
                    d.swap(nd);
                    break;
                }
            }
        }
        cout << pref << '\n';
    }
    return 0;
}
