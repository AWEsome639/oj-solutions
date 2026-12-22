#include <bits/stdc++.h>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        string token;
        stack<double> stk;
        bool err = false;
        while (iss >> token) {
            if (token=="+" || token=="-" || token=="*" || token=="/") {
                if (stk.size() < 2) {
                    err = true;
                    break;
                }
                double b = stk.top(); stk.pop();
                double a = stk.top(); stk.pop();
                if (token == "+") stk.push(a + b);
                else if (token == "-") stk.push(a - b);
                else if (token == "*") stk.push(a * b);
                else if (token == "/") {
                    if (fabs(b) < 1e-10) {
                        err = true;
                        break;
                    }
                    stk.push(a / b);
                }
            } else {
                char* endptr;
                double num = strtod(token.c_str(), &endptr);
                if (*endptr != '\0') {
                    err = true;
                    break;
                }
                stk.push(num);
            }
        }
        if (err || stk.size() != 1) cout << "ERROR" << endl;
        else cout << fixed << setprecision(4) << stk.top() << endl;
    }
    return 0;
}