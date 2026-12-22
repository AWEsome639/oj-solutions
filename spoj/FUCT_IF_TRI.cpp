#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int a, b, c;
        cin >> a >> b >> c;
        if (a <= 0 || b <= 0 || c <= 0) {
            cout << "the length of triangular's edge must be greater than 0" << endl;
            continue;
        }
        if (a + b <= c || a + c <= b || b + c <= a) {
            cout << "three numbers a and b and c cannot make a triangular" << endl;
            continue;
        }
        int p = a + b + c;
        double s = p / 2.0;
        double area = sqrt(s * (s - a) * (s - b) * (s - c));
        cout << p << " ";
        cout << fixed << setprecision(3) << area << endl;
    }
    return 0;
}