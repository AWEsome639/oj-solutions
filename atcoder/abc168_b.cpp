#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int K;
    string S;
    cin >> K >> S;
    // If length of S is less than or equal to K, print S
    if ((int)S.size() <= K) {
        cout << S << endl;
    } else {
        // Otherwise, print first K characters + "..."
        cout << S.substr(0, K) << "..." << endl;
    }
    return 0;
}
