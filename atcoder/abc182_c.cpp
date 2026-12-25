#include <bits/stdc++.h>
using namespace std;

// This function returns the minimum number of digits to erase to make the number a multiple of 3
int main() {
    string N;
    cin >> N;
    int k = N.size();
    int sum = 0;
    vector<int> cnt(3, 0); // cnt[0]: count of digits % 3 == 0, cnt[1]: ... == 1, cnt[2]: ... == 2
    for (char c : N) {
        int d = c - '0';
        sum += d;
        cnt[d % 3]++;
    }
    int rem = sum % 3;
    if (rem == 0) {
        // Already a multiple of 3, erase 0 digits
        cout << 0 << endl;
        return 0;
    }
    // Try to erase 1 digit
    if (cnt[rem] >= 1 && k > 1) {
        // Can erase one digit whose digit%3==rem
        cout << 1 << endl;
        return 0;
    }
    // Try to erase 2 digits
    int other = 3 - rem;
    if (cnt[other] >= 2 && k > 2) {
        // Can erase two digits whose digit%3==other
        cout << 2 << endl;
        return 0;
    }
    // Impossible
    cout << -1 << endl;
    return 0;
}
