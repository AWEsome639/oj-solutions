#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;
    int Q;
    cin >> Q;

    // Mapping for each character 'a'..'z'
    // map[c] = current character that c maps to
    vector<char> map(26);
    for (int i = 0; i < 26; ++i) map[i] = 'a' + i;

    for (int i = 0; i < Q; ++i) {
        char c, d;
        cin >> c >> d;
        // For all x: if map[x] == c, set map[x] = d
        for (int j = 0; j < 26; ++j) {
            if (map[j] == c) map[j] = d;
        }
    }

    // Output the transformed string
    for (char ch : S) {
        cout << map[ch - 'a'];
    }
    cout << '\n';

    return 0;
}
