#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

long long applyOp(long long a, long long b, char op) {
    if (op == '+') return (a + b) % MOD;
    if (op == '-') return (a - b + MOD) % MOD;
    if (op == '*') return (a * b) % MOD;
    if (op == '/') {
        if (b == 0) return 0; // not expected
        return a / b;
    }
    return 0;
}

long long evaluate(const string &expr) {
    stack<long long> values;
    stack<char> ops;
    int n = expr.size();
    for (int i = 0; i < n; i++) {
        char c = expr[i];
        if (c == ' ') continue;
        if (isdigit(c)) {
            long long val = 0;
            while (i < n && isdigit(expr[i])) {
                val = (val * 10 + (expr[i] - '0')) % MOD;
                i++;
            }
            i--;
            values.push(val);
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.empty() && ops.top() != '(') {
                long long b = values.top(); values.pop();
                long long a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(a, b, op));
            }
            if (!ops.empty()) ops.pop(); // pop '('
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            while (!ops.empty() && precedence(ops.top()) >= precedence(c)) {
                long long b = values.top(); values.pop();
                long long a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(a, b, op));
            }
            ops.push(c);
        }
    }
    while (!ops.empty()) {
        long long b = values.top(); values.pop();
        long long a = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(applyOp(a, b, op));
    }
    return values.top();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    string line;
    getline(cin, line); // consume newline after T
    for (int tc = 1; tc <= T; tc++) {
        string expr;
        getline(cin, expr);
        // remove spaces
        string clean;
        for (char c : expr) {
            if (c != ' ') clean.push_back(c);
        }
        long long ans = evaluate(clean);
        cout << "Case #" << tc << ": " << ans << "\n";
    }
    return 0;
}
