#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) scanf("%lld", &A[i]);
    for (int i = 0; i < N; i++) scanf("%lld", &B[i]);
    
    bool hasPositive = false;
    for (int i = 0; i < N; i++) {
        if (A[i] > B[i]) {
            hasPositive = true;
            break;
        }
    }
    
    if (!hasPositive) {
        printf("No\n");
        return 0;
    }
    
    printf("Yes\n");
    for (int i = 0; i < N; i++) {
        if (i > 0) printf(" ");
        if (A[i] > B[i]) {
            printf("1000000000000000000");
        } else {
            printf("1");
        }
    }
    printf("\n");
    return 0;
}
