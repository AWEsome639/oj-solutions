#include <bits/stdc++.h>
using namespace std;

// Function to find the next permutation of a given number
bool nextPermutation(vector<int>& digits) {
    int n = digits.size();
    int i = n - 2;

    // Find the first decreasing element from the right
    while (i >= 0 && digits[i] >= digits[i + 1]) {
        i--;
    }

    // If no such element exists, the current permutation is the largest
    if (i < 0) {
        return false;
    }

    // Find the smallest element larger than digits[i] to the right of i
    int j = n - 1;
    while (digits[j] <= digits[i]) {
        j--;
    }

    // Swap the two elements
    swap(digits[i], digits[j]);

    // Reverse the elements to the right of i
    reverse(digits.begin() + i + 1, digits.end());

    return true;
}

int main() {
    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> digits(n);
        for (int i = 0; i < n; ++i) {
            cin >> digits[i];
        }

        // Find the next permutation
        if (nextPermutation(digits)) {
            for (int digit : digits) {
                cout << digit;
            }
            cout << endl;
        } else {
            cout << -1 << endl;
        }
    }

    return 0;
}
