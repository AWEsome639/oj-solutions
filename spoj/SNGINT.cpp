#include <bits/stdc++.h>
using namespace std;
string encodeInteger(int N) {
    if (N == 0) return "10";
    if (N == 1) return "1";
    vector<int> digits;
    int n = N;
    for (int d = 9; d >= 2; --d) {
        while (n % d == 0) { digits.push_back(d); n /= d; }
    }
    if (n > 1) return "-1";
    sort(digits.begin(), digits.end());
    string s;
    for (int d : digits) s.push_back(char('0' + d));
    return s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        cout << encodeInteger(N) << '\n';
    }
    return 0;
}
