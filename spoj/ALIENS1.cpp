#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1588244; // value of "LIFE" in base 42

int digitValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return c - 'a' + 36;
}

int parseBase42(const string &s) {
    long long value = 0;
    for (char c : s) {
        value = (value * 42 + digitValue(c)) % MOD;
    }
    return (int)value;
}

string toBase42(int x) {
    if (x == 0) return "0";

    string result;
    while (x > 0) {
        int d = x % 42;
        if (d < 10) {
            result.push_back(char('0' + d));
        } else if (d < 36) {
            result.push_back(char('A' + d - 10));
        } else {
            result.push_back(char('a' + d - 36));
        }
        x /= 42;
    }

    reverse(result.begin(), result.end());
    return result;
}

int powerMod(int base, const string &exponent) {
    int powBase[42];
    powBase[0] = 1;
    for (int i = 1; i < 42; ++i) {
        powBase[i] = (long long)powBase[i - 1] * base % MOD;
    }

    long long result = 1;

    for (char c : exponent) {
        int d = digitValue(c);

        // result = result^42 * base^d (mod MOD)
        long long r = result;
        long long r2 = r * r % MOD;
        long long r4 = r2 * r2 % MOD;
        long long r8 = r4 * r4 % MOD;
        long long r16 = r8 * r8 % MOD;
        long long r32 = r16 * r16 % MOD;

        long long r42 = r32 * r8 % MOD;
        r42 = r42 * r2 % MOD;

        result = r42 * powBase[d] % MOD;
    }

    return (int)result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        string A, op, B;
        cin >> A >> op >> B;

        int a = parseBase42(A);
        int answer;

        if (op == "+") {
            int b = parseBase42(B);
            answer = a + b;
            if (answer >= MOD) answer -= MOD;
        } else if (op == "-") {
            int b = parseBase42(B);
            answer = a - b;
            if (answer < 0) answer += MOD;
        } else if (op == "*") {
            int b = parseBase42(B);
            answer = (long long)a * b % MOD;
        } else {
            answer = powerMod(a, B);
        }

        cout << toBase42(answer) << '\n';
    }

    return 0;
}
