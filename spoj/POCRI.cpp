#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        int answer = 0;

        for (int m = 1; ; ++m) {
            // Region 1 is removed first, leaving regions 2..n.
            // Region 13 has zero-based index 11 in that remaining list.
            int last = 0;

            // Josephus recurrence for the last surviving position.
            for (int i = 2; i < n; ++i) {
                last = (last + m) % i;
            }

            if (last == 11) {
                answer = m;
                break;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
