#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input values
    long long A, B, C, K;
    cin >> A >> B >> C >> K;

    // Pick as many 1s as possible, up to K
    long long ones = min(A, K);
    K -= ones;

    // Pick as many 0s as possible, up to remaining K
    long long zeros = min(B, K);
    K -= zeros;

    // The rest (if any) must be -1s
    long long negs = K;

    // Calculate the sum: ones*1 + zeros*0 + negs*(-1)
    long long result = ones - negs;

    // Output the result
    cout << result << endl;
    return 0;
}
