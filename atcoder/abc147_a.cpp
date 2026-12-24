#include <bits/stdc++.h>
using namespace std;
int main() {
    int A, B, C;
    if (scanf("%d %d %d", &A, &B, &C) != 3) return 0;
    puts(A + B + C >= 22 ? "bust" : "win");
    return 0;
}
