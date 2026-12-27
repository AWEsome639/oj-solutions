#include <bits/stdc++.h>
using namespace std;

// Check if for given princess and prince cards, prince cannot lose no matter how badly he plays
bool prince_cannot_lose(vector<int> princess, vector<int> prince) {
    // Try all 6 permutations of prince's cards
    sort(prince.begin(), prince.end());
    do {
        // For this permutation, try all 6 permutations of princess's cards
        vector<int> p = princess;
        sort(p.begin(), p.end());
        do {
            int princess_wins = 0;
            for (int i = 0; i < 3; ++i) {
                if (p[i] > prince[i]) ++princess_wins;
            }
            if (princess_wins >= 2) {
                // In this pairing, princess can win at least 2 rounds
                return false;
            }
        } while (next_permutation(p.begin(), p.end()));
    } while (next_permutation(prince.begin(), prince.end()));
    // In all pairings, princess wins at most 1 round
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    while (true) {
        vector<int> princess(3), prince(2);
        cin >> princess[0] >> princess[1] >> princess[2] >> prince[0] >> prince[1];
        if (princess[0] == 0) break;
        // Mark used cards
        vector<bool> used(53, false);
        for (int x : princess) used[x] = true;
        for (int x : prince) used[x] = true;
        int answer = -1;
        for (int z = 1; z <= 52; ++z) {
            if (used[z]) continue;
            vector<int> prince3 = prince;
            prince3.push_back(z);
            if (prince_cannot_lose(princess, prince3)) {
                answer = z;
                break;
            }
        }
        cout << answer << '\n';
    }
    return 0;
}
