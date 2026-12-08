// B2020 分糖果：5 人围坐，按 1..5 顺序把手中糖果尽量均分 3 份（余数当场吃掉），
// 自己留一份，另两份给左右邻居。输出一轮后的 5 个数量 + 吃掉的糖果总数。
#include <bits/stdc++.h>
using namespace std;
int main(){
    long long c[5];
    for (int i = 0; i < 5; i++) if (scanf("%lld", &c[i]) != 1) return 0;
    long long eaten = 0;
    for (int i = 0; i < 5; i++) {
        long long part = c[i] / 3;          // 每份
        eaten += c[i] - part * 3;           // 余数当场吃掉
        c[i] = part;                        // 自己留一份
        int left = (i + 4) % 5, right = (i + 1) % 5;
        c[left] += part;                    // 给左邻居
        c[right] += part;                   // 给右邻居
    }
    printf("%lld %lld %lld %lld %lld\n", c[0], c[1], c[2], c[3], c[4]);
    printf("%lld\n", eaten);
    return 0;
}
