#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    long long V;
    cin >> Q >> V;

    priority_queue<long long> pq;
    while (Q--) {
        int type;
        cin >> type;
        if (type == 1) {
            long long t, w;
            cin >> t >> w;
            pq.push(w - t);
        } else {
            long long t;
            cin >> t;
            if (pq.empty()) {
                cout << -1 << "\n";
                continue;
            }
            long long a = pq.top();
            pq.pop();
            cout << min(V, a + t) << "\n";
        }
    }
    return 0;
}
