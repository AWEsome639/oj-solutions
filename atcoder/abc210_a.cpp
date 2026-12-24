#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // N: number of cabbages
    // A: threshold for price change
    // X: price for first A cabbages
    // Y: price for (A+1)-th and subsequent cabbages
    int N, A, X, Y;
    cin >> N >> A >> X >> Y;

    // Calculate total cost
    // For first min(N, A) cabbages, price is X
    // For remaining (if any), price is Y
    int cnt_x = min(N, A);
    int cnt_y = max(0, N - A);
    int total = cnt_x * X + cnt_y * Y;

    cout << total << endl;
    return 0;
}
