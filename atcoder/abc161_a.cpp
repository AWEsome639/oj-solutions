#include <bits/stdc++.h>
using namespace std;

int main() {
    int X, Y, Z;
    cin >> X >> Y >> Z;
    
    // Swap A and B: A becomes Y, B becomes X
    int A = Y;
    int B = X;
    int C = Z;
    
    // Swap A and C: A becomes Z, C becomes Y
    int newA = C;
    int newC = A;
    
    cout << newA << " " << B << " " << newC << endl;
    
    return 0;
}
