#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    queue<int> q;
    int n;
    cin >> n;

    for (int i = 0; i < n; ++i) {
        int op;
        cin >> op;

        if (op == 1) {
            int x;
            cin >> x;
            q.push(x);
        } else if (op == 2) {
            if (q.empty()) {
                cout << "ERR_CANNOT_POP\n";
            } else {
                q.pop();
            }
        } else if (op == 3) {
            if (q.empty()) {
                cout << "ERR_CANNOT_QUERY\n";
            } else {
                cout << q.front() << "\n";
            }
        } else if (op == 4) {
            cout << q.size() << "\n";
        }
    }

    return 0;
}
