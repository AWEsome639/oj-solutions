#include <bits/stdc++.h>
using namespace std;

int main() {
    int R;
    cin >> R;
    double pi = acos(-1.0);
    double circumference = 2.0 * pi * R;
    cout << fixed << setprecision(20) << circumference << "\n";
    return 0;
}
