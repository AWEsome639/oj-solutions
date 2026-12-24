#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    stable_sort(S.begin(), S.end(), [](const string& a, const string& b) {
        return a.size() < b.size();
    });
    string res;
    for (const string& s : S) res += s;
    cout << res << "\n";
    return 0;
}
