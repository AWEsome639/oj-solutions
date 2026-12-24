#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Start with 1 socket
    int sockets = 1;
    int strips = 0;
    // Keep adding power strips until we have at least B sockets
    while (sockets < B) {
        // Each strip adds (A - 1) sockets (uses 1, gives A)
        sockets += (A - 1);
        strips++;
    }
    cout << strips << endl;
    return 0;
}
