#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int A, P;
    cin >> A >> P;
    // Each apple can be cut into 3 pieces
    int total_pieces = P + 3 * A;
    // Each pie needs 2 pieces
    int pies = total_pieces / 2;
    cout << pies << endl;
    return 0;
}
