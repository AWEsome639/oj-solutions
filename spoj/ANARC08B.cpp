#include <bits/stdc++.h>
using namespace std;

// Display codes for digits 0 through 9 (official problem figure mapping; 9 = 107).
static const int SEG[10] = {63, 10, 93, 79, 106, 103, 119, 11, 127, 107};

long long decodeCode(const string &s) {
    long long value = 0;
    for (size_t i = 0; i + 2 < s.size(); i += 3) {
        int code = (s[i] - '0') * 100 + (s[i + 1] - '0') * 10 + (s[i + 2] - '0');
        int digit = -1;
        for (int d = 0; d < 10; ++d) {
            if (SEG[d] == code) {
                digit = d;
                break;
            }
        }
        value = value * 10 + digit;
    }
    return value;
}

string encodeCode(long long value) {
    string digits = to_string(value);
    string result;

    for (char ch : digits) {
        int d = ch - '0';
        int code = SEG[d];

        // Write the display code using exactly three decimal digits.
        result.push_back(char('0' + code / 100));
        result.push_back(char('0' + (code / 10) % 10));
        result.push_back(char('0' + code % 10));
    }

    return result;
}

string trim(const string &s) {
    size_t left = 0, right = s.size();

    while (left < right && isspace((unsigned char)s[left])) {
        ++left;
    }
    while (right > left && isspace((unsigned char)s[right - 1])) {
        --right;
    }

    return s.substr(left, right - left);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;

    while (getline(cin, line)) {
        line = trim(line);

        if (line.empty()) {
            continue;
        }
        if (line == "BYE") {
            break;
        }

        size_t plusPos = line.find('+');
        size_t equalPos = line.find('=');

        if (plusPos == string::npos || equalPos == string::npos || equalPos < plusPos) {
            continue;
        }

        string A = line.substr(0, plusPos);
        string B = line.substr(plusPos + 1, equalPos - plusPos - 1);

        long long a = decodeCode(A);
        long long b = decodeCode(B);
        long long c = a + b;

        cout << A << "+" << B << "=" << encodeCode(c) << '\n';
    }

    return 0;
}
