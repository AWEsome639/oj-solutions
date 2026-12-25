#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int X, Y;
    cin >> X >> Y; // Read train and bus fares
    int total = X + Y / 2; // Bus fare is half with the ticket
    cout << total << endl; // Output total cost
    return 0;
}
