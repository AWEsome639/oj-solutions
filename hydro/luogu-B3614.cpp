#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        stack<uint64_t> stk;

        while (n--) {
            string op;
            cin >> op;

            if (op == "push") {
                uint64_t x;
                cin >> x;
                stk.push(x);
            } else if (op == "pop") {
                if (stk.empty()) {
                    cout << "Empty\n";
                } else {
                    stk.pop();
                }
            } else if (op == "query") {
                if (stk.empty()) {
                    cout << "Anguei!\n";
                } else {
                    cout << stk.top() << '\n';
                }
            } else if (op == "size") {
                cout << stk.size() << '\n';
            }
        }
    }

    return 0;
}
