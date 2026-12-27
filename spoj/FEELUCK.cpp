#include <bits/stdc++.h>
using namespace std;

// FEELUCK - I'm feeling lucky (Google relevance)
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int kase = 1; kase <= T; ++kase) {
        vector<pair<string, int>> entries;
        int maxV = -1;
        for (int i = 0; i < 10; ++i) {
            string url;
            int v;
            cin >> url >> v;
            entries.emplace_back(url, v);
            if (v > maxV) maxV = v;
        }
        cout << "Case #" << kase << ":\n";
        for (const auto& p : entries) {
            if (p.second == maxV) {
                cout << p.first << '\n';
            }
        }
    }
    return 0;
}
