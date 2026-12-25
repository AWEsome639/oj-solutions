#include <bits/stdc++.h>
using namespace std;

// Function to compute the height of the k-th tower: h = k*(k+1)/2
// Given a (uncovered part of west tower), find k such that h - x = a
// Similarly for b (east tower, k+1)

int main() {
    int a, b;
    cin >> a >> b;

    // Try all possible k (tower index, 1-based)
    // The heights are: h1 = k*(k+1)/2, h2 = (k+1)*(k+2)/2
    // The uncovered parts: h1 - x = a, h2 - x = b
    // So: h2 - h1 = b - a
    // h2 - h1 = (k+1)*(k+2)/2 - k*(k+1)/2 = (k+1)
    // So: b - a = k+1 => k = b - a - 1

    int k = b - a - 1;
    // Now, h1 = k*(k+1)/2
    int h1 = k * (k + 1) / 2;
    int x = h1 - a;
    cout << x << endl;
    return 0;
}
