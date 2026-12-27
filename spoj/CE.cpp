#include <bits/stdc++.h>
using namespace std;

// Read lines until EOF, each line is "num oper num" (e.g., "6*7")
// Output the evaluated result per line

int main() {
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        int n = line.size();
        int i = 0;
        // Parse first number
        int a = 0;
        while (i < n && isdigit(line[i])) {
            a = a * 10 + (line[i] - '0');
            ++i;
        }
        // Operator
        char op = line[i++];
        // Parse second number
        int b = 0;
        while (i < n && isdigit(line[i])) {
            b = b * 10 + (line[i] - '0');
            ++i;
        }
        int res = 0;
        if (op == '+') res = a + b;
        else if (op == '-') res = a - b;
        else if (op == '*') res = a * b;
        cout << res << '\n';
    }
    return 0;
}
