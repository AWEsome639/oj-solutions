#include <bits/stdc++.h>
using namespace std;

// Function to strip trailing zeros from a string
string strip_trailing_zeros(const string& s) {
    int last = (int)s.size() - 1;
    while (last >= 0 && s[last] == '0') --last;
    if (last < 0) return "";
    return s.substr(0, last + 1);
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        string A, B;
        cin >> A >> B;
        // Pad shorter string with '0's on the right
        int n = max(A.size(), B.size());
        A += string(n - A.size(), '0');
        B += string(n - B.size(), '0');
        string res(n, '0');
        for (int i = 0; i < n; ++i) {
            res[i] = (A[i] == '1' && B[i] == '1') ? '1' : '0';
        }
        res = strip_trailing_zeros(res);
        if (res.empty()) cout << "relatively prime" << endl;
        else cout << res << endl;
    }
    return 0;
}
