#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    if (S == "Monday") cout << 5;
    else if (S == "Tuesday") cout << 4;
    else if (S == "Wednesday") cout << 3;
    else if (S == "Thursday") cout << 2;
    else cout << 1;
    cout << "\n";
    return 0;
}
