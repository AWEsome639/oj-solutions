#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    string S;
    cin >> N >> S;

    // Find the position of the first bad card ('1')
    int first_bad = 0;
    while (S[first_bad] != '1') ++first_bad;

    // If first_bad is even, Takahashi eats it; else, Aoki eats it
    if (first_bad % 2 == 0) {
        cout << "Takahashi" << endl;
    } else {
        cout << "Aoki" << endl;
    }
    return 0;
}
