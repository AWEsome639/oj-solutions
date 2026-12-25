#include <bits/stdc++.h>
using namespace std;

// Check if the string is beautiful: all letters occur even number of times
int main() {
    string w;
    cin >> w;
    // Array to count occurrences of each letter
    int cnt[26] = {0};
    for (char ch : w) {
        cnt[ch - 'a']++;
    }
    // Check if all counts are even
    for (int i = 0; i < 26; ++i) {
        if (cnt[i] % 2 != 0) {
            cout << "No" << endl;
            return 0;
        }
    }
    cout << "Yes" << endl;
    return 0;
}
