#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;

    // Collect required digits ('o') and forbidden digits ('x')
    vector<int> required, forbidden;
    for (int i = 0; i < 10; ++i) {
        if (S[i] == 'o') required.push_back(i);
        if (S[i] == 'x') forbidden.push_back(i);
    }

    // If more than 4 required digits, impossible to fit all in 4 digits
    if (required.size() > 4) {
        cout << 0 << endl;
        return 0;
    }

    int ans = 0;
    // Try all 4-digit PINs (0000 to 9999)
    for (int i = 0; i < 10000; ++i) {
        string pin = to_string(10000 + i).substr(1, 4); // ensures leading zeros
        set<int> used;
        bool ok = true;
        for (char c : pin) {
            int d = c - '0';
            if (S[d] == 'x') ok = false; // forbidden digit used
            used.insert(d);
        }
        // Check all required digits are present
        for (int d : required) {
            if (used.count(d) == 0) ok = false;
        }
        if (ok) ++ans;
    }
    cout << ans << endl;
    return 0;
}
