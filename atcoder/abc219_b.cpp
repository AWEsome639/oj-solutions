#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // declare strings S1, S2, S3, T
    string S1, S2, S3, T;
    // read input
    cin >> S1 >> S2 >> S3 >> T;
    // array to map '1','2','3' to S1,S2,S3
    string S[3] = {S1, S2, S3};
    // result string
    string res;
    // for each character in T
    for (char c : T) {
        // c is '1','2', or '3', so subtract '1' to get index 0,1,2
        res += S[c - '1'];
    }
    // output result
    cout << res << endl;
    return 0;
}
