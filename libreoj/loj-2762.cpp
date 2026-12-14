#include <bits/stdc++.h>
using namespace std;

// A[i][j] = best length of a valid train (alternating I O ... I) that starts
// using S[i..] and T[j..] with the next required character being 'I'.
// B[i][j] = best length of one (or more) additional cars when the next
// required character is 'O'; the extension must end with 'I'.
// Taking a car from S[i] moves to i+1 (never skipping), same for T.
int main() {
    int M, N;
    if (scanf("%d %d", &M, &N) != 2) return 0;
    static char S[2005], T[2005];
    scanf("%s %s", S, T);
    const int NEG = -1000000;
    vector<int> nextA(N + 1, 0), nextB(N + 1, NEG);
    vector<int> curA(N + 1, 0), curB(N + 1, NEG);
    int ans = 0;
    for (int i = M; i >= 0; i--) {
        for (int j = N; j >= 0; j--) {
            int a = NEG, b = NEG;
            if (i < M) {
                if (S[i] == 'I') a = max(a, 1 + max(0, nextB[j]));
                else if (nextA[j] > 0) b = max(b, 1 + nextA[j]);
            }
            if (j < N) {
                if (T[j] == 'I') a = max(a, 1 + max(0, curB[j + 1]));
                else if (curA[j + 1] > 0) b = max(b, 1 + curA[j + 1]);
            }
            curA[j] = (a == NEG ? 0 : a);
            curB[j] = b;
        }
        for (int j = 0; j <= N; j++) if (curA[j] > ans) ans = curA[j];
        nextA = curA;
        nextB = curB;
    }
    printf("%d\n", ans);
    return 0;
}
