#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    string line;
    getline(cin, line);

    while (T--) {
        getline(cin, line);

        // Skip blank lines if any.
        while (line.empty()) {
            if (!getline(cin, line)) break;
        }

        // Remove all whitespace characters.
        string s;
        for (char ch : line) {
            if (!isspace((unsigned char)ch)) {
                s.push_back(ch);
            }
        }

        // The right side is always 0.
        size_t eq = s.find('=');
        if (eq != string::npos) {
            s = s.substr(0, eq);
        }

        long long a = 0, b = 0, c = 0;

        int i = 0;
        while (i < (int)s.size()) {
            int sign = 1;

            if (s[i] == '+') {
                ++i;
            } else if (s[i] == '-') {
                sign = -1;
                ++i;
            }

            int start = i;
            while (i < (int)s.size() && s[i] != '+' && s[i] != '-') {
                ++i;
            }

            string term = s.substr(start, i - start);
            if (term.empty()) continue;

            // Read the numeric coefficient of this term.
            long long coef = 1;
            int p = 0;
            while (p < (int)term.size() && isdigit((unsigned char)term[p])) {
                ++p;
            }
            if (p > 0) {
                coef = 0;
                for (int j = 0; j < p; ++j) {
                    coef = coef * 10 + (term[j] - '0');
                }
            }

            if (term.find("x*x") != string::npos ||
                term.find("x^2") != string::npos) {
                a += sign * coef;
            } else if (term.find('x') != string::npos) {
                b += sign * coef;
            } else {
                c += sign * coef;
            }
        }

        long long discriminant = b * b - 4 * a * c;

        if (discriminant > 0) {
            cout << "Distinct real roots.\n";
        } else if (discriminant == 0) {
            cout << "Equal roots.\n";
        } else {
            cout << "Imaginary roots.\n";
        }
    }

    return 0;
}
