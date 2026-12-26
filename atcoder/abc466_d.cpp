#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<int> R(M), C(M);
    for (int i = 0; i < M; i++) {
        scanf("%d %d", &R[i], &C[i]);
    }
    
    vector<bool> rowSeen(N + 1, false), colSeen(N + 1, false);
    int count = 0;
    
    for (int i = M - 1; i >= 0; i--) {
        if (!rowSeen[R[i]] && !colSeen[C[i]]) {
            count++;
        }
        rowSeen[R[i]] = true;
        colSeen[C[i]] = true;
    }
    
    printf("%d\n", count);
    return 0;
}
