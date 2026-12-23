#include <bits/stdc++.h>
using namespace std;

int main() {
    int k1, k2, k3;
    while (cin >> k1 >> k2 >> k3) {
        if (k1 == 0 && k2 == 0 && k3 == 0) break;
        string s;
        cin >> s;

        int key[3] = {k1, k2, k3};

        // Process the three character groups one by one.
        // Group 0: [a-i], group 1: [j-r], group 2: [s-z] plus '_'
        for (int g = 0; g < 3; g++) {
            vector<int> pos;
            for (int i = 0; i < (int)s.size(); i++) {
                char c = s[i];
                int gi;
                if (c >= 'a' && c <= 'i') gi = 0;
                else if (c >= 'j' && c <= 'r') gi = 1;
                else gi = 2;  // 's'..'z' or '_'
                if (gi == g) pos.push_back(i);
            }

            int m = (int)pos.size();
            if (m == 0) continue;

            int r = key[g] % m;
            if (r == 0) continue;

            // Decryption is a right rotation by r inside this group.
            vector<char> old(m);
            for (int j = 0; j < m; j++) old[j] = s[pos[j]];

            for (int j = 0; j < m; j++) {
                int src = (j - r + m) % m;
                s[pos[j]] = old[src];
            }
        }

        cout << s << "\n";
    }
    return 0;
}
