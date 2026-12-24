#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string line;
    getline(cin, line);
    while (t--) {
        getline(cin, line);
        while (line.empty() && cin) getline(cin, line);
        stringstream ss(line);
        vector<string> tok;
        string s;
        while (ss >> s) tok.push_back(s);
        int n = ((int)tok.size() + 1) / 2;
        vector<string> val(n), op(max(0, n - 1));
        for (int i = 0; i < n; ++i) val[i] = tok[2 * i];
        for (int i = 0; i + 1 < n; ++i) op[i] = tok[2 * i + 1];
        vector<vector<ull>> T(n, vector<ull>(n, 0)), F(n, vector<ull>(n, 0));
        for (int i = 0; i < n; ++i) {
            if (val[i] == "T") T[i][i] = 1; else F[i][i] = 1;
        }
        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                ull tt = 0, ff = 0;
                for (int k = i; k < j; ++k) {
                    ull lt = T[i][k], lf = F[i][k], rt = T[k+1][j], rf = F[k+1][j];
                    if (op[k] == "and") {
                        tt += lt * rt;
                        ff += lf * rt + lt * rf + lf * rf;
                    } else if (op[k] == "or") {
                        tt += lt * rt + lt * rf + lf * rt;
                        ff += lf * rf;
                    } else { // xor
                        tt += lt * rf + lf * rt;
                        ff += lt * rt + lf * rf;
                    }
                }
                T[i][j] = tt; F[i][j] = ff;
            }
        }
        cout << T[0][n-1] << "\n";
    }
    return 0;
}
