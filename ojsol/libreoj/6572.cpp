// LOJ #6572 图灵机实验 1：1 进制加法
// 提交内容：图灵机状态转移表（夹在 --- 与 === 之间）
// 思路：q0 右行扫到 '='；q1 左行回到 '='；q2L 在 '=' 左侧寻找尚未消费的 '1'，
// 消费后写 '#'；q3R 右行穿过 '+', '1', '=' 到输出区空闲格写一个 '1'；
// q4out 左行穿过输出区与 '=' 回到源侧；源侧无 '1' 时 q2L 遇 B 停机于 qa。
#include <iostream>
using namespace std;

int main() {
    cout << "---\n";
    cout << "q0,1,1,R,q0\n";
    cout << "q0,+,+,R,q0\n";
    cout << "q0,=,=,R,q1\n";
    cout << "q1,B,B,L,q1\n";
    cout << "q1,=,=,L,q2L\n";
    cout << "q2L,1,#,R,q3R\n";
    cout << "q2L,+,+,L,q2L\n";
    cout << "q2L,#,#,L,q2L\n";
    cout << "q2L,=,=,L,q2L\n";
    cout << "q2L,B,B,N,qa\n";
    cout << "q3R,#,#,R,q3R\n";
    cout << "q3R,+,+,R,q3R\n";
    cout << "q3R,1,1,R,q3R\n";
    cout << "q3R,=,=,R,q3R\n";
    cout << "q3R,B,1,L,q4out\n";
    cout << "q4out,1,1,L,q4out\n";
    cout << "q4out,=,=,L,q2L\n";
    cout << "===\n";
    return 0;
}
