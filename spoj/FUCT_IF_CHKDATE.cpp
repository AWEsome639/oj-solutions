#include <bits/stdc++.h>
using namespace std;

bool isLeap(int y) {
    return (y%4==0 && y%100!=0) || (y%400==0);
}

int main() {
    int t; cin >> t;
    while(t--) {
        int m, d, y;
        cin >> m >> d >> y;
        bool valid = true;
        if(y <= 0) valid = false;
        else if(m < 1 || m > 12) valid = false;
        else {
            int daysInMonth[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
            int dim = daysInMonth[m];
            if(m == 2 && isLeap(y)) dim = 29;
            if(d < 1 || d > dim) valid = false;
        }
        cout << (valid ? "VALID\n" : "INVALID\n");
    }
    return 0;
}