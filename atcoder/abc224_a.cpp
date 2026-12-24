#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string S;
    cin >> S;
    int n = S.size();
    // Check if S ends with "ist"
    if (n >= 3 && S.substr(n - 3) == "ist") {
        cout << "ist" << endl;
    } else {
        cout << "er" << endl;
    }
    return 0;
}
