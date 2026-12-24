#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, X, T;
    cin >> N >> X >> T;
    // Calculate the number of batches needed (ceiling division)
    int batches = (N + X - 1) / X;
    // Total time is number of batches times T
    cout << batches * T << endl;
    return 0;
}
