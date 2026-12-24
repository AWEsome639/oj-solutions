#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<string, long long>> v(N);
    long long total = 0;
    for (int i = 0; i < N; ++i) { cin >> v[i].first >> v[i].second; total += v[i].second; }
    sort(v.begin(), v.end(), [](const pair<string, long long>& a, const pair<string, long long>& b) { return a.first < b.first; });
    cout << v[total % N].first << "\n";
    return 0;
}
