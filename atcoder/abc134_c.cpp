#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    scanf("%d", &N);
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &A[i]);
    }

    // Find the largest and second largest values in A
    int max1 = -1, max2 = -1;
    for (int i = 0; i < N; ++i) {
        if (A[i] > max1) {
            max2 = max1;
            max1 = A[i];
        } else if (A[i] > max2) {
            max2 = A[i];
        }
    }

    // For each A[i], output the answer
    for (int i = 0; i < N; ++i) {
        if (A[i] == max1) {
            printf("%d\n", max2);
        } else {
            printf("%d\n", max1);
        }
    }
    return 0;
}
