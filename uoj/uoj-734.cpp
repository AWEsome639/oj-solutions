// UOJ #734 【统一省选2022】预处理器
// 标准 IO（附件只有 .in/.ans，无 grader.cpp）=> 必须有 main
#include <iostream>
#include <string>
#include <map>
#include <set>

static std::map<std::string, std::string> defs;

static bool identChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_';
}

// st = 当前这条展开路径（祖先链）上「正在展开」的宏名集合
// 语义要点（样例 3 判定）：保护只沿祖先链，不向同级兄弟传播
static std::string expand(const std::string &s, const std::set<std::string> &st) {
    std::string out;
    out.reserve(s.size() * 2 + 16);
    size_t i = 0, len = s.size();
    while (i < len) {
        if (identChar(s[i])) {
            size_t j = i;
            while (j < len && identChar(s[j])) ++j;
            std::string name = s.substr(i, j - i);
            i = j;
            std::map<std::string, std::string>::const_iterator it = defs.find(name);
            if (it != defs.end() && st.find(name) == st.end()) {
                std::set<std::string> nst = st;   // 副本：本宏只对本支生效
                nst.insert(name);
                out += expand(it->second, nst);
            } else {
                out += name;                     // 未定义 或 递归展开 => 原样保留
            }
        } else {
            out += s[i++];
        }
    }
    return out;
}

static void stripCR(std::string &s) {
    while (!s.empty() && (s[s.size() - 1] == '\r' || s[s.size() - 1] == '\n')) s.erase(s.size() - 1);
}

static void trimRightSpaces(std::string &s) {
    while (!s.empty() && s[s.size() - 1] == ' ') s.erase(s.size() - 1);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);

    long long n = 0;
    if (!(std::cin >> n)) return 0;
    std::string line;
    std::getline(std::cin, line);            // 吃掉 n 所在行的剩余部分

    std::string buf;
    for (long long ln = 0; ln < n; ++ln) {
        if (!std::getline(std::cin, line)) line.clear();
        stripCR(line);
        if (!line.empty() && line[0] == '#') {
            if (line.size() >= 7 && line.compare(0, 7, "#define") == 0) {
                // "#define <name> <content>"，严格一个空格分隔；content 可为空
                size_t p = line.size() >= 8 ? 8 : line.size();   // 跳过 "#define "（防越界）
                size_t q = line.find(' ', p);
                std::string name, content;
                if (q == std::string::npos) { name = line.substr(p); content.clear(); }
                else { name = line.substr(p, q - p); content = line.substr(q + 1); }
                defs[name] = content;
            } else if (line.size() >= 6 && line.compare(0, 6, "#undef") == 0) {
                std::string name = line.substr(line.size() >= 7 ? 7 : line.size());  // 跳过 "#undef "
                trimRightSpaces(name);
                defs.erase(name);
            }
            buf.clear();                                        // 命令行输出空行
        } else {
            buf = expand(line, std::set<std::string>());
        }
        std::cout << buf << '\n';
    }
    return 0;
}
