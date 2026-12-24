#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    // Count of odd numbers from 1 to N is (N + 1) / 2
    int odd_count = (N + 1) / 2;
    // Calculate probability
    double prob = static_cast<double>(odd_count) / N;
    // Output with 10 decimal places
    cout << fixed << setprecision(10) << prob << endl;
    return 0;
}
