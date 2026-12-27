#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    scanf("%d", &T); // Read number of test cases
    for (int i = 1; i <= T; ++i) {
        int N;
        scanf("%d", &N); // Read the number N
        if (N % 30 == 0) {
            printf("Case #%d: H-Number\n", i);
        } else {
            printf("Case #%d: Not H-Number\n", i);
        }
    }
    return 0;
}
