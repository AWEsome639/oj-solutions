#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string out;
    while (T--) {
        priority_queue<long long> L;
        priority_queue<long long, vector<long long>, greater<long long>> R;
        long long x;
        while (cin >> x && x != 0) {
            if (x == -1) {
                out += to_string(L.top());
                out.push_back('\n');
                L.pop();
            } else {
                if (L.empty() || x <= L.top()) L.push(x);
                else R.push(x);
            }
            if (L.size() < R.size()) { L.push(R.top()); R.pop(); }
            else if (L.size() > R.size() + 1) { R.push(L.top()); L.pop(); }
        }
    }
    cout << out;
    return 0;
}
