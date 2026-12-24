#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    // Takahashi starts with white on day 0
    // He alternates color every day
    // If N is even, it's white; if odd, black
    if (N % 2 == 0) {
        cout << "White" << endl;
    } else {
        cout << "Black" << endl;
    }
    return 0;
}
