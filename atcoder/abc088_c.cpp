#include <bits/stdc++.h>
using namespace std;

// Check if the grid can be written as c_{i,j} = a_i + b_j
int main() {
    int c[3][3];
    // Read input
    for(int i=0;i<3;++i)
        for(int j=0;j<3;++j)
            cin >> c[i][j];

    // Try all possible a_1 in range [-100,100] (since c_{i,j} in [0,100])
    // But actually, we can fix a_1 = 0, and set b_j = c[0][j]
    // Then a_i = c[i][0] - b_0 = c[i][0] - c[0][0]
    // Then check if c[i][j] == a_i + b_j for all i,j

    int b[3], a[3];
    for(int j=0;j<3;++j)
        b[j] = c[0][j];
    for(int i=0;i<3;++i)
        a[i] = c[i][0] - c[0][0];

    bool ok = true;
    for(int i=0;i<3;++i)
        for(int j=0;j<3;++j)
            if(c[i][j] != a[i] + b[j])
                ok = false;

    cout << (ok ? "Yes" : "No") << endl;
    return 0;
}
