#include <bits/stdc++.h>
using namespace std;

int main() {
    int A, B, C, D;
    cin >> A >> B >> C >> D;
    int t_taka = A * 60 + B;
    int t_aoki = C * 60 + D;
    // Aoki has an extra 1 second, so compare in seconds
    int sec_taka = t_taka * 60;
    int sec_aoki = t_aoki * 60 + 1;
    if (sec_taka < sec_aoki) {
        cout << "Takahashi\n";
    } else {
        cout << "Aoki\n";
    }
    return 0;
}
