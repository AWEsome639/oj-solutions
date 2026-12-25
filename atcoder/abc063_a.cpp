#include <bits/stdc++.h>
using namespace std;

int main() {
    // Read two integers A and B
    int A, B;
    cin >> A >> B;
    // Calculate the sum
    int sum = A + B;
    // If sum is 10 or greater, output "error"
    if (sum >= 10) {
        cout << "error" << endl;
    } else {
        // Otherwise, output the sum
        cout << sum << endl;
    }
    return 0;
}
