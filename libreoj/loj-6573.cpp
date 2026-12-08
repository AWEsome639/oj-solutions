// LibreOJ #6573 图灵机实验 2：4 位 2 进制加法
//
// 题型：伪交互。本程序只向 stdout 打印一张图灵机状态转移表：
//   第一行 ---，最后一行 ===，中间每行形如  状态,读入,写入,方向,下一状态
// 判题机拿这张表去模拟固定输入 (四位01串)+(四位01串)= ，因此这里不读入任何东西。
//
// 纸带布局（输入恰好 10 格，其余格子恒为 'B'）：
//   下标   0  1  2  3   4   5  6  7  8    9
//   字符  a3 a2 a1 a0  '+'  b3 b2 b1 b0  '='
// 要求停机时第 10..14 格是 a+b 的 5 位二进制（第 10 格为最高位），
// 第 15 格仍为 'B'——即结果紧接 '=' 右侧，且以 B 结尾。
//
// 构造（状态名自带阶段与累加值，天然合并等价路径）：
//   x<k>_<acc>：读写头位于第 k 格、此前已累加 acc。
//     k=0..3 读 a3..a0，权重 8,4,2,1；k=4 读 '+'，acc 不变；
//     k=5..8 读 b3..b0，权重 8,4,2,1；k=9 读 '='，转 o<acc>_0。
//   o<s>_<j>：在第 10+j 格写 s 的第 j 位（j=0 为最高位），j=4 写完转 qa 停机。
//
// 正确性证明：
//   (1) 不变式：处理完第 k 格后 acc = Σ_{i<k 且第 i 格是二进制位} d_i·w_i，
//       其中权值 w = (8,4,2,1,·,8,4,2,1)。归纳：每步恰把当前位按其权值加入。
//       故读完第 8 格时 acc = a + b；第 9 格是 '='，acc 不变。
//   (2) 写阶段第 j 步写 (s>>(4-j))&1，正好是第 10+j 格的权 2^{4-j} 对应的位，
//       5 位写完即得 a+b 的标准 5 位二进制（a,b≤15 ⇒ a+b≤30<32，不会溢出到第 6 位）。
//   (3) 第 15 格及更右侧从未被写过，保持初始的 'B'，满足「以 B 结尾」。
//   (4) 步数：读 10 格 + 写 5 格 = 15 步 ≤ 10000，必停机。
//   另：0..9 格只被原样重写，输入不被破坏；结果窗口从 '=' 右侧（第 10 格）开始。
//
// 表的生成方式：枚举全部 16×16=256 组输入，收集机器实际走过的转移。
// 因而表中只有可达规则；同一个 (状态,读入字符) 若被赋成两条不同规则即为构造错误，
// 用 assert 兜底（正常数据下不会触发）。

#include <bits/stdc++.h>
using namespace std;

// 第 k 格二进制位的权值（8,4,2,1），非二进制位为 -1。
static const int kWeight[10] = {8, 4, 2, 1, -1, 8, 4, 2, 1, -1};

// 把 0..15 写成 4 位二进制串（高位在前）。
static string bits4(int v) {
    string s;
    for (int i = 3; i >= 0; --i) s.push_back(char('0' + ((v >> i) & 1)));
    return s;
}

int main() {
    // 键 (当前状态, 读入字符) -> 整条规则；map 同时完成去重与稳定排序。
    map<pair<string, char>, string> table;

    for (int a = 0; a < 16; ++a) {
        for (int b = 0; b < 16; ++b) {
            const string in = bits4(a) + "+" + bits4(b) + "=";  // 10 格
            int acc = 0;
            // 读阶段：第 0..9 格。
            for (int k = 0; k < 10; ++k) {
                const char ch = in[k];
                // 第 0 格由初始状态 q0 直接读入（等价于 x<0>_0）。
                string cur = (k == 0) ? string("q0")
                                      : "x" + to_string(k) + "_" + to_string(acc);
                string nxt;
                int nacc = acc;
                if (k == 9) {  // '=' 之后进入写阶段
                    nxt = "o" + to_string(acc) + "_0";
                } else {
                    if (kWeight[k] >= 0) nacc = acc + (ch - '0') * kWeight[k];
                    nxt = "x" + to_string(k + 1) + "_" + to_string(nacc);
                }
                const string rule = cur + "," + ch + "," + ch + ",R," + nxt;
                const pair<string, char> key(cur, ch);
                map<pair<string, char>, string>::iterator it = table.find(key);
                if (it == table.end()) {
                    table[key] = rule;
                } else {
                    assert(it->second == rule);  // 同一 (状态,字符) 不允许有两条规则
                }
                acc = nacc;
            }
            // 写阶段：第 10..14 格，写 a+b 的 5 位结果。
            const int sum = a + b;  // 0..30
            for (int j = 0; j < 5; ++j) {
                const int bit = (sum >> (4 - j)) & 1;
                string cur = "o" + to_string(sum) + "_" + to_string(j);
                string nxt = (j == 4) ? string("qa")
                                      : "o" + to_string(sum) + "_" + to_string(j + 1);
                const string rule = cur + ",B," + char('0' + bit) + ",R," + nxt;
                const pair<string, char> key(cur, 'B');
                map<pair<string, char>, string>::iterator it = table.find(key);
                if (it == table.end()) {
                    table[key] = rule;
                } else {
                    assert(it->second == rule);
                }
            }
        }
    }

    cout << "---\n";
    for (map<pair<string, char>, string>::const_iterator it = table.begin();
         it != table.end(); ++it) {
        cout << it->second << '\n';
    }
    cout << "===\n";
    return 0;
}
