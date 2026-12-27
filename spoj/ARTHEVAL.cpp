#include <bits/stdc++.h>
using namespace std;

// Recursive descent parser for the problem
// expr = term {op term}
// term = digit | '(' expr ')'
// op = + - *

string s;
int pos;
long long expr();

// Parse a term: digit or parenthesized expr
long long term() {
    if (s[pos] == '(') {
        ++pos; // skip '('
        long long val = expr();
        ++pos; // skip ')'
        return val;
    } else {
        long long val = s[pos] - '0';
        ++pos;
        return val;
    }
}

// Parse an expression: term {op term}, strictly left-to-right
long long expr() {
    long long val = term();
    while (pos < (int)s.size() && (s[pos] == '+' || s[pos] == '-' || s[pos] == '*')) {
        char op = s[pos++];
        long long nxt = term();
        if (op == '+') val += nxt;
        else if (op == '-') val -= nxt;
        else val *= nxt;
    }
    return val;
}

int main() {
    cin >> s;
    pos = 0;
    cout << expr() << endl;
    return 0;
}
