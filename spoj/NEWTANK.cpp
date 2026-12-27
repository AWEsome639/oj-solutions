#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T;
    for (int i = 1; i <= T; ++i) {
        int v, t;
        cin >> v >> t;
        cout << "Case #" << i << ": " << v * t << endl;
    }
    return 0;
}
