#include <bits/stdc++.h>
using namespace std;

string u128_to_string(unsigned __int128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) {
        s.push_back('0' + (int)(x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}


unsigned __int128 parse_u128(const string& s) {
    unsigned __int128 x = 0;
    for (char ch : s) x = x * 10 + (unsigned)(ch - '0');
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    while (cin >> m >> n) {
        if (m == 0 && n == 0) break;
        vector<string> grid(m);
        for (int i = 0; i < m; ++i) {
            cin >> grid[i];
        }

        int L = (m - 1) / 2;
        vector<unsigned __int128> a(L);
        int leftCol = 0;
        int rightEdge = n - 1;

        for (int k = 0; k < L; ++k) {
            int r = 1 + 2 * k;
            // parse integer starting at leftCol
            int pos = leftCol;
            while (pos < n && isdigit(grid[r][pos])) pos++;
            string numStr = grid[r].substr(leftCol, pos - leftCol);
            a[k] = parse_u128(numStr);

            // find '+' after the digits
            while (pos < n && grid[r][pos] != '+') pos++;
            // plusPos = pos
            leftCol = pos + 2; // start of dashes
        }

        // parse final denominator from row m-1
        string dStr;
        for (int c = leftCol; c <= rightEdge; ++c) {
            if (isdigit(grid[m-1][c])) dStr.push_back(grid[m-1][c]);
        }
        unsigned __int128 d = parse_u128(dStr);

        // fold backwards
        unsigned __int128 P = d, Q = 1;
        for (int k = L - 1; k >= 0; --k) {
            unsigned __int128 newP = a[k] * P + Q;
            unsigned __int128 newQ = P;
            P = newP;
            Q = newQ;
        }

        cout << u128_to_string(P) << " " << u128_to_string(Q) << "\n";
    }

    return 0;
}
