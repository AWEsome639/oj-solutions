// UOJ #982 【UNR #9】笔试 — NOI 笔试模拟题（提交答案型，无阶梯/无输入）
// 形态判据: attachment.zip 内只有 input1.txt（1 字节，空），无 xxx.h + grader.cpp
//           => 标准 IO 题，必须自带 main()。输入为空，全部答案硬编码输出。
// 输出: 51 行，第 i 行为第 i 题所选选项字母（多选按字母序拼接，无分隔符）。
// 评分: 初始 100 分，1~50 题每题不符扣 1 分；第 51 题不计入得分（仍输出）。
//
// 铁律 1：每个用到的类型都显式 include。
#include <cstdio>    // std::fputs / stdout / FILE
#include <cstddef>   // std::size_t
#include <array>     // std::array
#include <string>    // (注释用) 不依赖隐式传递的头

namespace {

// 题号 1..51 对应的选项字母集合（多选已按字母序排列）。
constexpr std::array<const char*, 51> kAns = {{
    /*  1 ASCII 含义                    */ "D",
    /*  2 删目录及内容 rm -r            */ "C",
    /*  3 g++ 仅编译到目标文件 -c       */ "A",
    /*  4 Linux 最高权限用户 root       */ "A",
    /*  5 math.h 函数需 -lm             */ "A",
    /*  6 文件名写入 tmp: ls > tmp      */ "A",
    /*  7 查看隐藏文件 ls -a            */ "B",
    /*  8 vim 强制退出不保存 :q!        */ "B",
    /*  9 vim 定位第 12 行 :12          */ "A",
    /* 10 时间限制=用户时间总和          */ "B",
    /* 11 Linux 换行符 \n               */ "B",
    /* 12 DIRECT 与 Direct 不同         */ "B",
    /* 13 默认内存=以硬件资源为限         */ "D",
    /* 14 源码大小默认 <100KB           */ "C",
    /* 15 使用禁止代码 => 本题 0 分      */ "A",
    /* 16 丢失密码条, 总成绩扣 5 分      */ "C",
    /* 17 不能提前离开考场               */ "B",
    /* 18 超时 3% 申诉不受理             */ "B",
    /* 19 超大规模集成电路               */ "D",
    /* 20 全国青少年信息学奥林匹克竞赛    */ "A",
    /* 21 LAN = 局域网                  */ "C",
    /* 22 存储程序原理 = 冯·诺依曼      */ "B",
    /* 23 一字节 = 8 位                  */ "C",
    /* 24 RAM = 随机存取存储器           */ "A",
    /* 25 直接识别执行 = 机器语言        */ "A",
    /* 26 信息基本表示形式 = 二进制数码  */ "B",
    /* 27 管理硬/软件资源 = 操作系统     */ "B",
    /* 28 2025 年第 37 届 IOI           */ "C",
    /* 29 2025 年第 42 届 NOI           */ "B",
    /* 30 考试结束举手交密码条           */ "A",
    /* 31 STL 无使用限制                 */ "B",
    /* 32 ./a.out < 1.in                */ "B",
    /* 33 ./prog > 1.out                */ "B",
    /* 34 当前路径 pwd                   */ "C",
    /* 35 进程 ps                        */ "A",
    /* 36 终止前台 Ctrl+C                */ "B",
    /* 37 复制文件 cp src dst            */ "B",
    /* 38 计时 time ./test               */ "C",
    /* 39 kill $pid                     */ "C",
    /* 40 仅 tmp.py 有 x 位              */ "C",
    /* 41 切回桌面 Ctrl+Alt+F7           */ "C",
    /* 42 虚拟终端切换 Ctrl+Alt+Fn       */ "C",
    /* 43 高级语言程序称源程序           */ "A",
    /* 44 复评忘记密码, 需承担扣分        */ "D",
    /* 45 选手目录下与题名相符的目录     */ "A",
    /* 46 强制退出并保存 :wq :x ZZ       */ "ABD",
    /* 47 可携带: 手表, 无存储功能笔      */ "AB",
    /* 48 禁止: 网络/fork/额外文件/执行   */ "ABCD",
    /* 49 有效文件: 答案文件, 源程序      */ "BD",
    /* 50 开始前不得 登录/翻看/键盘/触摸   */ "ABCD",
    /* 51 不计分（UOJ 命题人名单）        */ "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                           "abcdefghijklmnopqrstuvwxyz"
}};

}  // namespace

int main() {
    // 输入为空；不需要读入任何东西。
    std::array<char, 64> buf{};
    for (std::size_t i = 0; i < kAns.size(); ++i) {
        std::size_t n = 0;
        for (const char* p = kAns[i]; *p != '\0' && n + 2 < buf.size(); ++p) {
            buf[n++] = *p;
        }
        buf[n++] = '\n';
        buf[n] = '\0';
        std::fputs(buf.data(), stdout);
    }
    return 0;
}
