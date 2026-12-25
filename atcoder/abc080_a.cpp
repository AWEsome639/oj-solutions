#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, A, B;
    cin >> N >> A >> B;
    // Calculate fee for Plan 1 and Plan 2
    int fee1 = N * A;
    int fee2 = B;
    // Output the minimum fee
    cout << min(fee1, fee2) << endl;
    return 0;
}
