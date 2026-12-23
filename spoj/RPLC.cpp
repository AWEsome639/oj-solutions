#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    for (int t = 1; t <= T; ++t) {
        int N;
        cin >> N;

        vector<int> cokes(N);
        for (int i = 0; i < N; ++i) {
            cin >> cokes[i];
        }

        long long current_energy = 0;
        long long min_energy = 0;

        for (int i = 0; i < N; ++i) {
            current_energy += cokes[i];
            if (current_energy < 0) {
                min_energy = max(min_energy, -current_energy);
            }
        }

        cout << "Scenario #" << t << ": " << min_energy + 1 << "\n";
    }

    return 0;
}
