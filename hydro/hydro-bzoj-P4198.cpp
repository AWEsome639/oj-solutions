#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    typedef pair<ll,int> Node;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    for (int i = 0; i < n; i++) {
        ll w;
        cin >> w;
        pq.push({w, 0});
    }
    if (n <= 1) { cout << 0 << "\n" << 0 << "\n"; return 0; }
    int rem = (n - 1) % (k - 1);
    int pad = (rem == 0) ? 0 : (k - 1 - rem);
    for (int i = 0; i < pad; i++) pq.push({0, 0});
    ll total = 0;
    while (pq.size() > 1) {
        ll sum = 0;
        int mx = 0;
        for (int t = 0; t < k; t++) {
            Node cur = pq.top(); pq.pop();
            sum += cur.first;
            mx = max(mx, cur.second);
        }
        total += sum;
        pq.push({sum, mx + 1});
    }
    cout << total << "\n" << pq.top().second << "\n";
    return 0;
}
