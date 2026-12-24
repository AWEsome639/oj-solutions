#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read the number of drafts for each problem type
    int A1, A2, A3, A4;
    cin >> A1 >> A2 >> A3 >> A4;

    // The maximum number of contests is the minimum among the four
    int ans = min({A1, A2, A3, A4});

    // Output the answer
    cout << ans << endl;

    return 0;
}
