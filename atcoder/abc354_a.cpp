#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long H;
    if (!(cin >> H)) return 0;
    long long height = 0, add = 1;
    int day = 0;
    while (height <= H) {
        height += add;
        add *= 2;
        ++day;
    }
    cout << day << "\n";
    return 0;
}
