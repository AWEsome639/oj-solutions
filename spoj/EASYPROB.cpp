#include <bits/stdc++.h>
using namespace std;

// Function to recursively represent n as sum of powers of 2
void print_pow2(int n) {
    if (n == 0) {
        cout << "0";
        return;
    }
    vector<int> exps;
    int exp = 0;
    while (n) {
        if (n & 1) exps.push_back(exp);
        n >>= 1;
        ++exp;
    }
    // Print from highest to lowest exponent
    for (int i = exps.size() - 1; i >= 0; --i) {
        if (i != exps.size() - 1) cout << "+";
        if (exps[i] == 0) {
            cout << "2(0)";
        } else if (exps[i] == 1) {
            cout << "2";
        } else {
            cout << "2(";
            print_pow2(exps[i]);
            cout << ")";
        }
    }
}

int main() {
    int nums[] = {137, 1315, 73, 136, 255, 1384, 16385};
    for (int i = 0; i < 7; ++i) {
        cout << nums[i] << "=";
        print_pow2(nums[i]);
        cout << endl;
    }
    return 0;
}
