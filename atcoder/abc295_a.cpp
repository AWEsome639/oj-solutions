#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    set<string> target = {"and", "not", "that", "the", "you"};
    bool ok = false;
    for (int i = 0; i < N; ++i) {
        string w; cin >> w;
        if (target.count(w)) ok = true;
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
