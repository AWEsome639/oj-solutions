#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, L;
    cin >> N >> L;

    // Calculate total flavor sum
    int total = 0;
    for (int i = 0; i < N; ++i) {
        total += L + i;
    }

    // Find the apple whose flavor is closest to zero
    int min_abs = INT_MAX;
    int eat = L; // flavor to eat
    for (int i = 0; i < N; ++i) {
        int flavor = L + i;
        if (abs(flavor) < min_abs) {
            min_abs = abs(flavor);
            eat = flavor;
        }
    }

    // Output the result
    cout << total - eat << endl;
    return 0;
}
