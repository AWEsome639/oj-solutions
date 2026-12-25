#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int x, a, b;
    cin >> x >> a >> b; // Read positions

    // Calculate absolute distances
    int distA = abs(x - a);
    int distB = abs(x - b);

    // Output the closer store
    if (distA < distB) {
        cout << "A" << endl;
    } else {
        cout << "B" << endl;
    }

    return 0;
}
