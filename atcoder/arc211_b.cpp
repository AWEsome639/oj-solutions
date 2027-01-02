#include <bits/stdc++.h>
using namespace std;
int main(){
    int x, y, z;
    if (scanf("%d %d %d", &x, &y, &z) != 3) return 0;
    vector<vector<int>> S(3);
    if (x == y) {
        S[0].assign(x, 0);
        S[1].assign(z, 0);
        S[2].assign(z, 0);
    } else {
        S[0].assign(y, 0);
        S[1].assign(z, 1);
        for (int i = 0; i < x; ++i) S[1].push_back(0);
        S[2].assign(y, 0);
        for (int i = 0; i < z; ++i) S[2].push_back(1);
    }
    for (int i = 0; i < 3; ++i) {
        printf("%d", (int)S[i].size());
        for (int v : S[i]) printf(" %d", v);
        printf("\n");
    }
    return 0;
}
