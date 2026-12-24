#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C;
    cin >> A >> B >> C;
    // If Takahashi starts (C == 0)
    if (C == 0) {
        // If Takahashi has more candies, he wins
        if (A > B) cout << "Takahashi" << endl;
        // If Aoki has more candies, he wins
        else if (A < B) cout << "Aoki" << endl;
        // If equal, Aoki wins (since he moves second)
        else cout << "Aoki" << endl;
    } else {
        // If Aoki starts (C == 1)
        if (B > A) cout << "Aoki" << endl;
        else if (B < A) cout << "Takahashi" << endl;
        // If equal, Takahashi wins (since he moves second)
        else cout << "Takahashi" << endl;
    }
    return 0;
}
