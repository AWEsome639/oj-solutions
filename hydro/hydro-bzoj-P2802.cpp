#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<ll> A(n + 1), B(n + 1);
    for (int i = 1; i <= n; i++) cin >> A[i];
    for (int i = 1; i <= n; i++) cin >> B[i];
    priority_queue<pair<ll,int>> pq;
    ll stock = 0;
    for (int i = 1; i <= n; i++) {
        stock += A[i];
        pq.push({B[i], i});
        stock -= B[i];
        while (stock < 0 && !pq.empty()) {
            auto cur = pq.top(); pq.pop();
            stock += cur.first;
        }
    }
    vector<int> chosen;
    while (!pq.empty()) { chosen.push_back(pq.top().second); pq.pop(); }
    sort(chosen.begin(), chosen.end());
    cout << chosen.size() << "\n";
    for (size_t i = 0; i < chosen.size(); i++) {
        if (i) cout << " ";
        cout << chosen[i];
    }
    cout << "\n";
    return 0;
}
