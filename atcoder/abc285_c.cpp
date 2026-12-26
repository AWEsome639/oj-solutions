#include <bits/stdc++.h>
using namespace std;

// Function to compute 26^k
long long pow26(int k) {
    long long res = 1;
    for (int i = 0; i < k; ++i) res *= 26;
    return res;
}

int main() {
    string S;
    cin >> S;
    int n = S.size();
    // Count total number of strings with length less than n
    long long idx = 0;
    long long p = 1;
    for (int len = 1; len < n; ++len) {
        idx += pow26(len);
    }
    // Now, process S as a base-26 number (A=1, ..., Z=26)
    for (int i = 0; i < n; ++i) {
        idx += (S[i] - 'A') * pow26(n - i - 1);
    }
    // Add 1 for S itself
    idx += 1;
    cout << idx << endl;
    return 0;
}
