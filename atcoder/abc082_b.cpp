#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string s, t;
    cin >> s >> t;

    // Sort s in ascending order to get the smallest possible s'
    sort(s.begin(), s.end());
    // Sort t in descending order to get the largest possible t'
    sort(t.begin(), t.end(), greater<char>());

    // Compare the two strings
    if (s < t) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
