#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Calculate the three possible results
    int sum = A + B;
    int diff = A - B;
    int prod = A * B;
    // Find the maximum among them
    int ans = max({sum, diff, prod});
    cout << ans << endl;
    return 0;
}
