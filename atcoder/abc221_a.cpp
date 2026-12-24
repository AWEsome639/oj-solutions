#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Each magnitude increase multiplies energy by 32
    // So, answer is 32^(A-B)
    int diff = A - B;
    int ans = 1;
    for (int i = 0; i < diff; ++i) {
        ans *= 32;
    }
    cout << ans << endl;
    return 0;
}
