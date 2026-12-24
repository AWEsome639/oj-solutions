#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    int ans;
    if (N >= 1 && N <= 125) {
        ans = 4;
    } else if (N >= 126 && N <= 211) {
        ans = 6;
    } else if (N >= 212 && N <= 214) {
        ans = 8;
    }
    cout << ans << endl;
    return 0;
}
