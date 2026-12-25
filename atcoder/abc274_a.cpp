#include <bits/stdc++.h>
using namespace std;

// ABC274 A: print B/A rounded to 3 decimal places.
// Exact integer rounding of B/A * 1000: floor(B*1000/A + 1/2)
// = floor((2000*B + A) / (2*A)).
int main() {
    int A, B;
    cin >> A >> B;
    int scaled = (B * 2000 + A) / (2 * A);
    cout << scaled / 1000 << '.' << setw(3) << setfill('0') << scaled % 1000 << '\n';
    return 0;
}
