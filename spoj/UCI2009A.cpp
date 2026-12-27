#include <bits/stdc++.h>
using namespace std;

// Convert base-36 character to integer (0-35)
int char_to_int(char c) {
    if ('0' <= c && c <= '9') return c - '0';
    return c - 'A' + 10;
}

// Convert integer (0-35) to base-36 character
char int_to_char(int x) {
    if (x < 10) return '0' + x;
    return 'A' + (x - 10);
}

// Add two base-36 numbers represented as strings
string add_base36(const string &a, const string &b) {
    int n = a.size(), m = b.size();
    int i = n - 1, j = m - 1, carry = 0;
    string res;
    while (i >= 0 || j >= 0 || carry) {
        int x = (i >= 0) ? char_to_int(a[i--]) : 0;
        int y = (j >= 0) ? char_to_int(b[j--]) : 0;
        int sum = x + y + carry;
        res += int_to_char(sum % 36);
        carry = sum / 36;
    }
    // Remove leading zeros by reversing and trimming
    while (res.size() > 1 && res.back() == '0') res.pop_back();
    reverse(res.begin(), res.end());
    return res;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        string x1, x2;
        cin >> x1 >> x2;
        cout << add_base36(x1, x2) << '\n';
    }
    return 0;
}
