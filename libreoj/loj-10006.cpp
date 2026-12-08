// loj-10006 「一本通 1.1 练习 2」数列分段
// 题意：把长度 N 的正整数数列分成尽量少的连续段，每段和不超过 M。
// 做法：贪心 —— 能塞进当前段就塞，塞不下就新开一段。复杂度 O(N)。
#include <cstdio>
using namespace std;

int main() {
    int n;
    long long M;
    scanf("%d %lld", &n, &M);
    long long sum = 0;
    int cnt = 1;
    for (int i = 0; i < n; i++) {
        long long x;
        scanf("%lld", &x);
        if (sum + x > M) {
            cnt++;
            sum = x;
        } else {
            sum += x;
        }
    }
    printf("%d\n", cnt);
    return 0;
}
