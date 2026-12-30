#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    map<string,int> cnt;
    for (int i = 0; i < n; ++i) {
        string s; cin >> s;
        cnt[s]++;
    }
    bool ok = true;
    for (char r = '1'; r <= '4'; ++r) {
        for (char g : {'A','B','C'}) {
            string s; s += r; s += g;
            if (cnt[s] < 1) ok = false;
        }
    }
    for (char g : {'A','B','C'}) {
        string s; s += '5'; s += g;
        if (cnt[s] < 2) ok = false;
    }
    cout << (ok ? "TAK" : "NIE") << '\n';
    return 0;
}
