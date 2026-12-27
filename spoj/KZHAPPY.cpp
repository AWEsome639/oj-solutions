#include <bits/stdc++.h>
using namespace std;

// Function to compute sum of squares of digits
int sum_sq_digits(int x) {
    int res = 0;
    while (x) {
        int d = x % 10;
        res += d * d;
        x /= 10;
    }
    return res;
}

// Function to check if a number is happy
bool is_happy(int x) {
    // All numbers will eventually fall below 1000
    // So we can use a bool array of size 1000 to detect cycles
    bool seen[100000] = {0};
    while (x != 1 && !seen[x]) {
        seen[x] = true;
        x = sum_sq_digits(x);
    }
    return x == 1;
}

int main() {
    // Precompute first 500 happy numbers
    vector<int> happy;
    for (int x = 1; happy.size() < 500; ++x) {
        if (is_happy(x)) happy.push_back(x);
    }
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        cout << happy[n - 1] << '\n';
    }
    return 0;
}
