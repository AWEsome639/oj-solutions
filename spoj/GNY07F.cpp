#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    string dummy;
    getline(cin, dummy);

    for (int tc = 1; tc <= N; ++tc) {
        string s;
        getline(cin, s);

        int depth = 0;
        int maxDepth = 0;

        for (char c : s) {
            if (c == '[') {
                ++depth;
                if (depth > maxDepth) maxDepth = depth;
            } else if (c == ']') {
                --depth;
            }
        }

        long long monkeys = 1LL << maxDepth;
        cout << tc << ' ' << monkeys << '\n';
    }

    return 0;
}
