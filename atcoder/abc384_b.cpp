#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, R;
    cin >> N >> R;
    for (int i = 0; i < N; ++i) {
        int D, A;
        cin >> D >> A;
        // Check if rating update applies
        if (D == 1) {
            // Div.1: 1600 <= R <= 2799
            if (1600 <= R && R <= 2799) {
                R += A;
            }
        } else {
            // Div.2: 1200 <= R <= 2399
            if (1200 <= R && R <= 2399) {
                R += A;
            }
        }
    }
    cout << R << endl;
    return 0;
}
