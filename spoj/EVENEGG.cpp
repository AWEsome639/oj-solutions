#include<bits/stdc++.h>
using namespace std;
int main() {
    int H, n, G, X;
    while(cin >> H >> n >> G >> X) {
        long long D = H + 1LL * n * G;
        long long door = 7;
        if(door > D) {
            cout << door << endl;
        } else {
            long long k = (D - door) / X + 1;
            cout << door + k * X << endl;
        }
    }
    return 0;
}