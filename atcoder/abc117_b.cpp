#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> L(N);
    int sum = 0;
    int mx = 0;
    for (int i = 0; i < N; ++i) {
        cin >> L[i];
        sum += L[i];
        if (L[i] > mx) mx = L[i];
    }
    // The polygon can be drawn iff the longest side is strictly less than the sum of the others
    if (mx < sum - mx) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
