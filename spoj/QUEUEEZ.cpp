#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    deque<int> q;
    string out;
    out.reserve(1 << 20);
    while (T--) {
        int op;
        cin >> op;
        if (op == 1) {
            int n;
            cin >> n;
            q.push_back(n);
        } else if (op == 2) {
            if (!q.empty()) q.pop_front();
        } else if (op == 3) {
            if (q.empty()) out += "Empty!\n";
            else { out += to_string(q.front()); out += '\n'; }
        }
    }
    cout << out;
    return 0;
}
