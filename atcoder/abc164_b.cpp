#include <bits/stdc++.h>
using namespace std;

int main() {
    int A, B, C, D;
    cin >> A >> B >> C >> D;
    
    // Takahashi attacks first, then Aoki, alternating.
    // Takahashi wins if he can reduce Aoki's health to <=0 before Aoki reduces his to <=0.
    // Number of attacks needed by Takahashi: ceil(C / B)
    // Number of attacks needed by Aoki: ceil(A / D)
    // Takahashi attacks first, so if his required attacks <= Aoki's required attacks, he wins.
    
    int takahashi_attacks = (C + B - 1) / B;
    int aoki_attacks = (A + D - 1) / D;
    
    if (takahashi_attacks <= aoki_attacks) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
