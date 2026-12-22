#include <bits/stdc++.h>
using namespace std;
int main() {
    int s;
    cin >> s;
    if (s < 0) {
        cout << "total second must be a positive integer";
    } else {
        int h = s / 3600;
        int m = (s % 3600) / 60;
        int sec = s % 60;
        cout << setw(2) << setfill('0') << h << ":"
             << setw(2) << setfill('0') << m << ":"
             << setw(2) << setfill('0') << sec;
    }
    return 0;
}