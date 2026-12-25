#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N; // Read age

    if (N == 1) {
        // If age is 1, print Hello World
        cout << "Hello World" << endl;
    } else if (N == 2) {
        // If age is 2, read two integers and print their sum
        int A, B;
        cin >> A >> B;
        cout << (A + B) << endl;
    }
    return 0;
}
