#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C;
    cin >> A >> B >> C;
    // Calculate how much water can be poured into Bottle 1
    int can_pour = A - B;
    // The actual amount poured is the minimum of can_pour and C
    int poured = min(can_pour, C);
    // The remaining water in Bottle 2
    int remain = C - poured;
    cout << remain << endl;
    return 0;
}
