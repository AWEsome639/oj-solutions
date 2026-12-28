#include <bits/stdc++.h>
using namespace std;

using u128 = unsigned __int128;

string to_string_u128(u128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) {
        s.push_back('0' + (int)(x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

u128 parse_u128(const string& s) {
    u128 res = 0;
    for (char c : s) {
        res = res * 10 + (u128)(c - '0');
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    int case_no = 0;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string sp, sq;
        ss >> sp >> sq;
        if (sp == "0" && sq == "0") break;
        case_no++;
        u128 p = parse_u128(sp);
        u128 q = parse_u128(sq);

        cout << "Case " << case_no << ":\n";
        cout << sp << " / " << sq << "\n";

        // Euclid algorithm to get quotients
        vector<u128> terms;
        u128 a = p, b = q;
        while (b != 0) {
            u128 t = a / b;
            terms.push_back(t);
            u128 r = a % b;
            a = b;
            b = r;
        }
        // terms now has quotients, last one >= 2 (since p>q>0)
        // Replace last L by L-1 and append 1
        if (!terms.empty()) {
            terms.back() -= 1;
            terms.push_back(1);
        }

        // Build diagram bottom-up
        vector<string> rows = {"1"};
        int W = 1;
        for (int i = (int)terms.size() - 2; i >= 0; --i) {
            string sa = to_string_u128(terms[i]);
            int off = (int)sa.length() + 3;
            int newW = off + W;

            // numerator row: off + (W-1)/2 dots + "1" + dots to newW
            int left_dots = off + (W - 1) / 2;
            int right_dots = newW - left_dots - 1;
            string numrow = string(left_dots, '.') + "1" + string(right_dots, '.');

            // line row: sa + ".+." + string(W, '-')
            string linerow = sa + ".+." + string(W, '-');

            // old rows prefixed with off dots
            vector<string> new_rows;
            new_rows.push_back(numrow);
            new_rows.push_back(linerow);
            for (const string& r : rows) {
                new_rows.push_back(string(off, '.') + r);
            }
            rows = move(new_rows);
            W = newW;
        }

        for (const string& r : rows) {
            cout << r << "\n";
        }
    }
    return 0;
}
