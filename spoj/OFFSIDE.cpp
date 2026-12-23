#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int A, D;
        cin >> A >> D;
        if (A == 0 && D == 0) break;

        vector<int> attackers(A), defenders(D);
        for (int i = 0; i < A; ++i) cin >> attackers[i];
        for (int i = 0; i < D; ++i) cin >> defenders[i];

        sort(attackers.begin(), attackers.end());
        sort(defenders.begin(), defenders.end());

        // The nearest attacker is offside only if strictly closer to the
        // goal line than the second nearest defender.
        cout << (attackers[0] < defenders[1] ? 'Y' : 'N') << '\n';
    }

    return 0;
}
