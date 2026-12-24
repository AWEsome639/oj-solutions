#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<long long,int>> v(N);
    for (int i = 0; i < N; ++i) { cin >> v[i].first; v[i].second = i + 1; }
    sort(v.begin(), v.end(), greater<pair<long long,int>>());
    cout << v[1].second << "\n";
    return 0;
}
