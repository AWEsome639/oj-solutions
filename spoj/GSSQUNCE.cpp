#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> a(N);
        unordered_map<int, int> freq;
        for (int i = 0; i < N; ++i) {
            cin >> a[i];
            ++freq[a[i]];
        }
        bool ok = (N >= 2);
        for (auto &p : freq) {
            if (p.second > 2) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}
