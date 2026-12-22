#include<bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int r, h;
        cin >> r >> h;
        const double PI = 3.14;
        if (h <= 0) {
            cout << "the height of cylinder must be greater than 0" << endl;
        } else if (r <= 0) {
            cout << "the radius of cylinder must be greater than 0" << endl;
        } else {
            double volume = PI * r * r * h;
            double tsa = 2 * PI * r * (r + h);
            cout << fixed << setprecision(2) << volume << " " << tsa << endl;
        }
    }
    return 0;
}