#include <bits/stdc++.h>
// Easy Stack Problem Solution
// Fast IO, no boost, no GCC builtins

using namespace std;

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    vector<int> stk;
    string out;
    while (T--) {
        int op;
        cin >> op;
        if (op == 1) {
            int n;
            cin >> n;
            stk.push_back(n);
        } else if (op == 2) {
            if (!stk.empty()) stk.pop_back();
        } else if (op == 3) {
            if (stk.empty()) {
                out += "Empty!\n";
            } else {
                out += to_string(stk.back()) + '\n';
            }
        }
    }
    cout << out;
    return 0;
}
