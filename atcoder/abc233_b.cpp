#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int L, R;
    string S;
    // Read L, R and S
    cin >> L >> R >> S;
    // Convert to 0-based indices
    L--; R--;
    // Reverse the substring from L to R (inclusive)
    reverse(S.begin() + L, S.begin() + R + 1);
    // Output the result
    cout << S << endl;
    return 0;
}
