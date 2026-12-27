#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    string line;
    while (getline(cin, line)) {
        if (line == ".") break;
        istringstream iss(line);
        string W;
        int n;
        iss >> W >> n;
        int len = W.size();
        string S;
        for (int i = 0; i < n; ++i) S += W;
        for (int r = 0; r < len; ++r) {
            cout << S.substr(r, len * n - r) << S.substr(0, r) << '\n';
        }
    }
    return 0;
}
