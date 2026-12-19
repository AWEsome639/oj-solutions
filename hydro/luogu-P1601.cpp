#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    if (!(cin >> a)) return 0;
    cin >> b;

    // Strip leading zeros so that "0" stays as "0"
    size_t pa = a.find_first_not_of('0');
    a = (pa == string::npos) ? string("0") : a.substr(pa);
    size_t pb = b.find_first_not_of('0');
    b = (pb == string::npos) ? string("0") : b.substr(pb);

    // Add column by column from the least significant digit
    vector<char> res;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res.push_back((char)('0' + sum % 10));
        carry = sum / 10;
    }

    // The digits were produced in reverse order
    for (int k = (int)res.size() - 1; k >= 0; --k) cout << res[k];
    cout << '\n';
    return 0;
}
