#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, A, B;
    // Read input values
    cin >> N >> A >> B;
    // Calculate total cost for train
    int train_cost = N * A;
    // Output the minimum of train_cost and taxi cost
    cout << min(train_cost, B) << endl;
    return 0;
}
