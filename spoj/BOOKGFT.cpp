#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int T;
    cin >> T;
    while (T--) {
        int M, N;
        cin >> M >> N;
        if (M == 0) {
            cout << "NO" << endl; // avoid division by zero
        } else if (N % M == 0) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    return 0;
}
