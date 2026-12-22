#include<bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while(t--) {
        int r; cin >> r;
        if(r <= 0) {
            cout << "the radius must be greater than 0" << endl;
        } else {
            double pi = acos(-1.0);
            double peri = 2 * pi * r;
            double area = pi * r * r;
            cout << fixed << setprecision(6) << peri << " " << area << endl;
        }
    }
    return 0;
}