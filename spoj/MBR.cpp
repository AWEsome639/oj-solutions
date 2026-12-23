#include <bits/stdc++.h>
using namespace std;

int parseToken(const string &s) {
    if (s.size() == 1 && isalpha((unsigned char)s[0])) {
        return toupper((unsigned char)s[0]) - 'A' + 10;
    }
    int value = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] >= '0' && s[i] <= '9') {
            value = value * 10 + (s[i] - '0');
        }
    }
    return value;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        string baseToken, digitToken, multiplierToken;
        if (!(ss >> baseToken >> digitToken >> multiplierToken)) {
            continue;
        }

        int base = parseToken(baseToken);
        int lastDigit = parseToken(digitToken);
        int multiplier = parseToken(multiplierToken);

        int carry = 0;
        int digit = lastDigit;
        int length = 0;

        do {
            int total = digit * multiplier + carry;
            digit = total % base;
            carry = total / base;
            ++length;
        } while (carry != 0 || digit != lastDigit);

        cout << length << '\n';
    }

    return 0;
}
