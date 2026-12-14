#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    queue<long long> q;
    stack<long long> st;
    priority_queue<long long> mx;
    priority_queue<long long, vector<long long>, greater<long long> > mn;
    bool okQ = true, okS = true, okM = true, okm = true;
    for (int i = 0; i < N; ++i) {
        int opt; long long v;
        cin >> opt >> v;
        if (opt == 1) {
            q.push(v); st.push(v); mx.push(v); mn.push(v);
        } else {
            if (okQ) { if (q.empty() || q.front() != v) okQ = false; else q.pop(); }
            if (okS) { if (st.empty() || st.top() != v) okS = false; else st.pop(); }
            if (okM) { if (mx.empty() || mx.top() != v) okM = false; else mx.pop(); }
            if (okm) { if (mn.empty() || mn.top() != v) okm = false; else mn.pop(); }
        }
    }
    cout << (okQ ? "Yes" : "No") << '\n';
    cout << (okS ? "Yes" : "No") << '\n';
    cout << (okM ? "Yes" : "No") << '\n';
    cout << (okm ? "Yes" : "No") << '\n';
    return 0;
}
// Time: O(N log N), Memory: O(N)
