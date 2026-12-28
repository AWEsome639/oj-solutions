#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (cin >> s) {
        // Trim leading zeros
        size_t pos = s.find_first_not_of('0');
        if (pos == string::npos) {
            s = "0";
        } else {
            s = s.substr(pos);
        }
        if (s == "1") {
            cout << "1\n";
            continue;
        }
        // Multiply by 2
        string mul = s;
        int carry = 0;
        for (int i = (int)mul.size() - 1; i >= 0; --i) {
            int d = (mul[i] - '0') * 2 + carry;
            mul[i] = char('0' + (d % 10));
            carry = d / 10;
        }
        if (carry) {
            mul.insert(mul.begin(), char('0' + carry));
        }
        // Subtract 2
        int borrow = 2;
        for (int i = (int)mul.size() - 1; i >= 0 && borrow > 0; --i) {
            int d = (mul[i] - '0') - borrow;
            if (d < 0) {
                d += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            mul[i] = char('0' + d);
        }
        // Strip leading zeros
        pos = mul.find_first_not_of('0');
        if (pos == string::npos) {
            mul = "0";
        } else {
            mul = mul.substr(pos);
        }
        cout << mul << "\n";
    }
    return 0;
}
