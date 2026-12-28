#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string cmd, val;
        ss >> cmd >> val;
        if (cmd == "end") break;
        int R;
        if (cmd.substr(0, 2) == "to") {
            R = -stoi(cmd.substr(2));
        } else { // from
            R = -stoi(cmd.substr(4));
        }
        if (cmd.substr(0, 2) == "to") {
            long long N = stoll(val);
            if (N == 0) {
                cout << "0\n";
                continue;
            }
            string digits;
            while (N != 0) {
                long long rem = ((N % R) + R) % R;
                digits.push_back('0' + (int)rem);
                N = (N - rem) / (-R);
            }
            reverse(digits.begin(), digits.end());
            cout << digits << "\n";
        } else {
            long long v = 0;
            for (char c : val) {
                v = v * (-R) + (c - '0');
            }
            cout << v << "\n";
        }
    }
    return 0;
}
