#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) { cin >> A[i]; --A[i]; }
    vector<char> called(N, 0);
    for (int i = 0; i < N; ++i) if (!called[i]) called[A[i]] = 1;
    vector<int> ans;
    for (int i = 0; i < N; ++i) if (!called[i]) ans.push_back(i + 1);
    cout << ans.size() << "\n";
    for (int i = 0; i < (int)ans.size(); ++i) { if (i) cout << ' '; cout << ans[i]; }
    cout << "\n";
    return 0;
}
