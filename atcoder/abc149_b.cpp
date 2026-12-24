#include <bits/stdc++.h>
using namespace std;

int main() {
    long long A, B, K;
    cin >> A >> B >> K;
    
    if (K <= A) {
        A -= K;
    } else {
        K -= A;
        A = 0;
        if (K <= B) {
            B -= K;
        } else {
            B = 0;
        }
    }
    
    cout << A << " " << B << endl;
    return 0;
}
