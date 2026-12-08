// LOJ 2315 「NOIP2017」时间复杂度
// 模拟：用栈维护当前仍存活的循环变量和它是否真正执行、是否贡献一个 n 次幂。
//   F i x y：
//     - 变量 i 与栈中任一存活变量重名 => ERR（即使外层循环不执行也算语法错误）；
//     - 若外层循环不执行，本层也不执行（act=false），不贡献复杂度；
//     - x=n,y=n : 执行，幂 +0； x=n,y=数字 : 不执行（n 远大于 100）；
//       x=数字,y=n : 执行，幂 +1； 都数字 : x<=y 才执行，幂 +0。
//   E：栈空 => ERR；否则弹栈，若被弹层是执行中的且幂 +1 则当前幂减 1。
// 过程中记录当前幂的最大值，最后与输入的 O(n^w) 比对；栈非空 => ERR。
// 复杂度 O(L) 每程序。
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <sstream>
#include <iostream>

struct Frame {
    char var;
    int add;    // 本层贡献的 n 次幂（0 或 1）
    bool act;   // 本层是否真正执行（外层都执行且 x<=y）
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int L;
        std::string comp;
        std::cin >> L >> comp;
        int want = 0;
        if (comp != "O(1)") {
            size_t p = comp.find('^');
            want = std::stoi(comp.substr(p + 1, comp.size() - p - 2));
        }
        std::string line;
        std::getline(std::cin, line);   // 吃掉行尾

        std::vector<Frame> stk;
        bool err = false;
        int cur = 0, best = 0;

        for (int i = 0; i < L; ) {
            if (!std::getline(std::cin, line)) break;
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t'))
                line.pop_back();
            if (line.empty()) continue;   // 空行不占行数
            ++i;
            if (line[0] == 'F') {
                std::istringstream iss(line);
                char F, v;
                std::string x, y;
                iss >> F >> v >> x >> y;

                for (size_t k = 0; k < stk.size(); ++k)
                    if (stk[k].var == v) err = true;   // 变量重名

                bool parentAct = stk.empty() ? true : stk.back().act;
                bool xN = (x == "n"), yN = (y == "n");
                bool enter; int add = 0;
                if (xN && yN)      { enter = true;  add = 0; }
                else if (xN)       { enter = false; add = 0; }   // n > 任意 <=100 的数
                else if (yN)       { enter = true;  add = 1; }
                else {
                    int xv = std::stoi(x), yv = std::stoi(y);
                    enter = (xv <= yv);
                    add = 0;
                }
                bool act = parentAct && enter;
                if (act) { cur += add; if (cur > best) best = cur; }
                stk.push_back({v, add, act});
            } else {   // 'E'
                if (stk.empty()) { err = true; continue; }
                if (stk.back().act) cur -= stk.back().add;
                stk.pop_back();
            }
        }
        if (!stk.empty()) err = true;

        if (err) puts("ERR");
        else puts(best == want ? "Yes" : "No");
    }
    return 0;
}
