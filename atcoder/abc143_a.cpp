#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Total covered length is at most 2*B, but cannot exceed A
    int covered = min(A, 2 * B);
    // Uncovered length is the rest
    int uncovered = A - covered;
    // If negative, output 0
    cout << max(0, uncovered) << endl;
    return 0;
}
