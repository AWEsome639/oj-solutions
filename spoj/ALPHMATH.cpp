#include <bits/stdc++.h>
using namespace std;

// Convert alphabet string (A-J) to integer
long long alpha_to_int(const string& s) {
    long long res = 0;
    for (char c : s) {
        res = res * 10 + (c - 'A');
    }
    return res;
}

// Convert integer to alphabet string (A-J), handle zero and negative
string int_to_alpha(long long n) {
    if (n == 0) return "A";
    string res;
    bool neg = n < 0;
    n = abs(n);
    while (n > 0) {
        res += char('A' + (n % 10));
        n /= 10;
    }
    reverse(res.begin(), res.end());
    if (neg) res = "-" + res;
    return res;
}

int main() {
    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        string a, op, b;
        iss >> a >> op >> b;
        long long x = alpha_to_int(a);
        long long y = alpha_to_int(b);
        long long res = 0;
        if (op == "+") res = x + y;
        else if (op == "-") res = x - y;
        else if (op == "*") res = x * y;
        else if (op == "/") res = x / y;
        cout << int_to_alpha(res) << endl;
    }
    return 0;
}
