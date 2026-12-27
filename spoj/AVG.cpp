#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int t;
    cin >> t; // Read number of test cases
    while (t--) {
        int n;
        cin >> n; // Read number of integers in this test case
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x; // Read each integer
            sum += x; // Add to sum
        }
        cout << (sum / n) << endl; // Output integer division result
    }
    return 0;
}
