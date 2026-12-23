#include <bits/stdc++.h>
using namespace std;
string subtractStrings(const string &desc, const string &asc) {
    int n = (int)desc.size();
    vector<int> res(n);
    int borrow = 0;
    for (int i = n - 1; i >= 0; --i) {
        int d = (desc[i] - '0') - (asc[i] - '0') - borrow;
        if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
        res[i] = d;
    }
    int pos = 0;
    while (pos + 1 < n && res[pos] == 0) ++pos;
    string s;
    s.reserve(n - pos);
    for (int i = pos; i < n; ++i) s.push_back(char('0' + res[i]));
    return s;
}
bool isSmallPrime(int x) { return x == 2 || x == 3 || x == 5 || x == 7; }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string out;
    while (T--) {
        int n;
        cin >> n;
        while (n--) {
            string num;
            cin >> num;
            string asc = num, desc = num;
            sort(asc.begin(), asc.end());
            sort(desc.begin(), desc.end(), greater<char>());
            string diff = subtractStrings(desc, asc);
            int S = 0;
            for (char c : diff) S += c - '0';
            bool div9 = (S % 9 == 0);
            bool div6 = (((diff.back() - '0') % 2 == 0) && (S % 3 == 0));
            bool magic = div6 && div9;
            int c = S;
            while (c > 10) {
                int ns = 0;
                while (c > 0) { ns += c % 10; c /= 10; }
                c = ns;
            }
            out.push_back(magic ? 'Y' : 'N');
            if (c == 0) out += "ZER";
            else if (c == 1) out += "ONE";
            else if (c % 2 == 0) out += (c == 2 ? "EP" : "ENP");
            else out += (isSmallPrime(c) ? "OP" : "ONP");
            if (!magic) {
                if (!div6 && !div9) out += "EQL";
                else if (!div6 && div9) out += "LTN";
                else out += "GTN";
            }
            out.push_back('\n');
        }
    }
    cout << out;
    return 0;
}
