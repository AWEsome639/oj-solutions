#include <bits/stdc++.h>
using namespace std;

// Compound interest simulation
int main() {
    long long X;
    cin >> X;
    long long balance = 100;
    int years = 0;
    while (balance < X) {
        balance += balance / 100; // Add 1% interest, discard fraction
        years++;
    }
    cout << years << endl;
    return 0;
}
