#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;

    // Option 1: Press A twice: A + (A-1)
    int option1 = A + (A - 1);

    // Option 2: Press B twice: B + (B-1)
    int option2 = B + (B - 1);

    // Option 3: Press A once, B once: A + B
    int option3 = A + B;

    // Output the maximum of the three options
    cout << max({option1, option2, option3}) << endl;

    return 0;
}
