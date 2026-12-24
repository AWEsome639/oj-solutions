#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    string s1 = "", s2 = "";
    for (int i = 0; i < b; i++) s1 += char('0' + a);
    for (int i = 0; i < a; i++) s2 += char('0' + b);
    if (s1 < s2) cout << s1 << "\n";
    else cout << s2 << "\n";
    return 0;
}
