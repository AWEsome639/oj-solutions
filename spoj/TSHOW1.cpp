#include <bits/stdc++.h>
using namespace std;

// Function to find the k-th amusing number
string findAmusingNumber(long long k) {
    string result;
    while (k > 0) {
        // Determine whether to append '5' or '6'
        if (k % 2 == 1) {
            result += '5';
        } else {
            result += '6';
        }
        k = (k - 1) / 2;
    }
    reverse(result.begin(), result.end());
    return result;
}

int main() {
    int N;
    cin >> N;
    while (N--) {
        long long k;
        cin >> k;
        cout << findAmusingNumber(k) << endl;
    }
    return 0;
}
