// UOJ #518 【美团杯2020测试赛】系统测试  ——  输出型题目（提交 os1.out，不是交互题）
//
// 官方下发的可执行文件（os_linux32/os_linux64/os_mac/os_win32.exe）本质是：
//   读入 team_id（随机种子） → 线性同余发生器预热 1000 次 → 再取一个数 v
//   → 写文件 large.ans，内容恰为一行： "%d %d\n"  即  team_id v
// 三个平台下发的二进制反汇编结果完全一致，故本程序直接复现该算法。
//
// 用法：编译后运行（可把种子从 stdin 传入；不传则用官方公布的 99565380），
//       屏幕输出即为 os1.out 的全部内容，同时也会写出 large.ans。
//   例：g++ -O2 -std=c++14 -o gen uoj-518.cpp && ./gen > os1.out

#include <cstdio>

namespace {

// 反汇编得到的常量：x = (x * 10000005 + 20150609) mod 998244353，返回 x / 100
const long long MUL = 10000005LL;
const long long ADD = 20150609LL;
const long long MOD = 998244353LL;

int state;  // 即原程序的全局 Gen 对象里那个 int

int next() {
    state = static_cast<int>((static_cast<long long>(state) * MUL + ADD) % MOD);
    return state / 100;
}

}  // namespace

int main() {
    int team_id = 99565380;  // 题面 UPD 公布的身份种子
    if (std::scanf("%d", &team_id) != 1) team_id = 99565380;  // EOF 时用默认种子

    state = team_id;
    for (int i = 1; i <= 1000; ++i) (void)next();  // 预热，丢弃结果

    std::FILE *out = std::fopen("large.ans", "w");
    int v = next();
    if (out) {
        std::fprintf(out, "%d %d\n", team_id, v);
        std::fclose(out);
    }
    std::printf("%d %d\n", team_id, v);  // 便于 ./gen > os1.out
    return 0;
}
