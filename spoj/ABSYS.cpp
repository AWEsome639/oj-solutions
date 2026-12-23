#include <bits/stdc++.h>
using namespace std;

// strip leading and trailing whitespace
string trimStr(const string &s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

// true if this token was damaged by an ink blot
bool hasBlot(const string &s) {
    return s.find("machula") != string::npos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    string line;
    getline(cin, line); // finish the line containing T

    for (int tc = 0; tc < T; ++tc) {
        // skip blank separator lines, then read the equation
        line.clear();
        while (getline(cin, line)) {
            if (!trimStr(line).empty()) break;
        }

        size_t pPlus = line.find('+');
        size_t pEq = line.find('=');
        if (pPlus == string::npos || pEq == string::npos || pPlus > pEq) continue;

        string aStr = trimStr(line.substr(0, pPlus));
        string bStr = trimStr(line.substr(pPlus + 1, pEq - pPlus - 1));
        string cStr = trimStr(line.substr(pEq + 1));

        long long A = 0, B = 0, C = 0;

        if (hasBlot(aStr)) {
            B = stoll(bStr);
            C = stoll(cStr);
            A = C - B;              // recover the first operand
        } else if (hasBlot(bStr)) {
            A = stoll(aStr);
            C = stoll(cStr);
            B = C - A;              // recover the second operand
        } else {
            A = stoll(aStr);
            B = stoll(bStr);
            C = A + B;              // recover the result
        }

        cout << A << " + " << B << " = " << C << "\n";
    }

    return 0;
}
