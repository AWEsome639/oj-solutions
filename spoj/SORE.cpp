#include <bits/stdc++.h>
using namespace std;

// SORE - who gets punished
// Input: N (1 <= N <= 1000)
// Output: "the first" if first student gets punished, else "the second"

int main() {
    int N;
    cin >> N;
    if (N % 2 == 0) {
        cout << "the first" << endl;
    } else {
        cout << "the second" << endl;
    }
    return 0;
}
