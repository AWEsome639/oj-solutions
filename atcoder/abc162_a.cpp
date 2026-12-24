#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    if (N / 100 == 7 || (N / 10) % 10 == 7 || N % 10 == 7) puts("Yes");
    else puts("No");
    return 0;
}
