// UOJ #1093 【UNR #10】笔试 —— 提交答案题（answer-only）
//
// 形态依据：附件 attachment.zip 仅含 input1.txt（1 字节，内容 "\n"），
//           无 *.h、无 grader.cpp  ⇒  标准 IO 题，必须有 main。
//
// 题意：45 道单选（1..45）+ 6 道多选（46..51）。
//       初始 100 分，1..50 题与标准答案逐个比对，不同则扣 1 分；第 51 题不计分。
//       输入文件内容无关紧要（input1.txt 全是空白），本题只要求输出答案。
//
// 输出格式：51 行，第 i 行 = 第 i 题的答案字母（多选题按字母升序拼接，无分隔符）。

#include <cstdio>   // std::fread, std::fflush, stdin/stdout
#include <cstdlib>  // std::size_t
#include <cstring>  // std::memset
#include <string>   // std::string
#include <vector>   // std::vector
#include <iostream> // std::cout / std::cerr

namespace {

// 第 1..51 题的答案。多选题（46..51）连续字母升序。
// 依据：NOI 系列赛笔试题库口径（见 uoj-1093.md 的逐题依据）。
const char *const kAns[51] = {
    /*  1 */ "C",    // 丢失密码条：请工作人员处理，总成绩扣 5 分
    /*  2 */ "B",    // 宣布开始前不允许登录/翻阅/触碰输入设备
    /*  3 */ "D",    // 现代微机逻辑组件：大规模和超大规模集成电路
    /*  4 */ "A",    // 赛场指定自测工具：SelfEval
    /*  5 */ "B",    // SelfEval 结果不能作为正式成绩
    /*  6 */ "C",    // NOI 机试操作系统：Linux
    /*  7 */ "C",    // 改名：mv <旧文件名> <新文件名>
    /*  8 */ "B",    // 执行当前目录程序：./a.out
    /*  9 */ "A",    // 用 1.in 测试：./a.out < 1.in
    /* 10 */ "B",    // 输出重定向到文件：./prog_1 > 1.out
    /* 11 */ "B",    // 查看隐藏文件：ls -a
    /* 12 */ "C",    // 杀同名后台进程：killall test
    /* 13 */ "A",    // 生成调试信息：-g
    /* 14 */ "C",    // 生成全部警告：-Wall
    /* 15 */ "B",    // 只编译不链接：-c
    /* 16 */ "C",    // 指定输出文件名：-o
    /* 17 */ "B",    // 使用 math.h 函数：-lm
    /* 18 */ "A",    // 调试程序：gdb
    /* 19 */ "B",    // NOI Linux 默认 shell：bash
    /* 20 */ "A",    // 查看进程：ps
    /* 21 */ "B",    // 终止死循环：Ctrl-C
    /* 22 */ "A",    // 查看文件大小：ls -l
    /* 23 */ "C",    // 三个文件中仅 a.sh 有执行位（-rwx）
    /* 24 */ "C",    // 源文件默认限制：不超过 100KB
    /* 25 */ "D",    // 无另行说明时内存限制：以硬件资源为限
    /* 26 */ "B",    // Linux 换行符：\n
    /* 27 */ "B",    // FOLDER 与 Folder 是不同目录（大小写敏感）
    /* 28 */ "A",    // 最高权限用户：root
    /* 29 */ "D",    // 虚拟终端切换：Ctrl+Alt+Fn
    /* 30 */ "D",    // 虚拟终端切回桌面：Ctrl+Alt+Fn
    /* 31 */ "B",    // 文件不可与所在文件夹同名
    /* 32 */ "C",    // 高级语言写的程序称源程序
    /* 33 */ "D",    // C++ 源文件扩展名：cpp
    /* 34 */ "B",    // 源文件名由试题名称+后缀构成，一律小写
    /* 35 */ "A",    // 答案文件存于选手目录下与考题名称符合的目录
    /* 36 */ "C",    // 文件名大小写错误：0 分
    /* 37 */ "B",    // 因文件名错被判 0 分，复评请求不会被接受
    /* 38 */ "A",    // 含禁止代码：本场考试成绩以 0 分处理
    /* 39 */ "D",    // 复评：书面申请经领队/现场工作人员/科学委员会主席签字后提交评测组
    /* 40 */ "B",    // 时间限制 = 运行所耗用用户时间总和的上限
    /* 41 */ "A",    // 超出时限 0.005s 也算超时
    /* 42 */ "B",    // 仅机器故障且经工作人员确认记录可申请延时
    /* 43 */ "B",    // 不能提前离开考场
    /* 44 */ "A",    // 考试结束保存好密码条，用于复测
    /* 45 */ "B",    // IT = 信息技术
    /* 46 */ "ABD",  // 保存并退出：:wq、:x、ZZ
    /* 47 */ "BD",   // 有效文件类型：答案文件、源程序
    /* 48 */ "ABDE", // 禁止：访问网络 / fork 等生成进程 / 打开规定外文件 / 运行其它程序
    /* 49 */ "BCD",  // 题目类型：非交互式程序题、答案提交题、交互式程序题
    /* 50 */ "AB",   // 可携带：无存储网络功能的笔、手表
    /* 51 */ "ABCEG" // 不计入得分（本题唯一非知识性设问）
};

// 自检：返回越界/格式问题条数，0 表示全部合法。
int validate() {
    int bad = 0;
    for (int i = 0; i < 51; ++i) {
        const std::string s(kAns[i]);
        if (s.empty() || s.size() > 5) { ++bad; continue; }
        if (i < 45 && s.size() != 1) ++bad;          // 1..45 单选：恰好 1 个字母
        if (i >= 45 && i <= 49 && s.size() < 2) ++bad; // 46..50 多选：至少 2 个字母
        // 1..50 题只有 A..E 五个选项；第 51 题有 A..H（含 Qwen、rAInbow）。
        const char maxOpt = (i == 50) ? 'H' : 'E';
        for (std::size_t j = 0; j < s.size(); ++j) {
            if (s[j] < 'A' || s[j] > maxOpt) ++bad;   // 越界即非法
            if (j && s[j] <= s[j - 1]) ++bad;         // 升序去重
        }
    }
    return bad;
}

} // namespace

int main() {
    // 输入内容与作答无关，但仍按标准 IO 把它读干净（避免任何“未读入”疑虑）。
    char buf[1 << 16];
    std::size_t total = 0, nread = 0;
    while ((nread = std::fread(buf, 1, sizeof(buf), stdin)) > 0) total += nread;
    (void)total;

    const int bad = validate();
    if (bad != 0) {
        std::cerr << "[self-check] invalid answer table, bad=" << bad << "\n";
        return 1; // 自检不过绝不输出半成品
    }

    std::string out;
    out.reserve(200);
    for (int i = 0; i < 51; ++i) {
        out += kAns[i];
        out += '\n';
    }
    std::fwrite(out.data(), 1, out.size(), stdout);
    std::fflush(stdout);
    return 0;
}
