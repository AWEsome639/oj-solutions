// UOJ #734 【统一省选2022】预处理器
// 标准 IO（附件只有 preprocessor1/2/3.in/.ans，无 xxx.h、无 grader.cpp）=> 必须有 main
//
// v2 = 上一版（朴素递归） + 「当前路径 ∩ 该宏的可达宏集合 = ∅ ⇒ 记忆化展开结果」
//   可达集 R(m) := m 的 content 里出现的标识符，以及其中已定义宏的 content 里的标识符，
//                 递归闭包（保守取「全部标识符」，不做「是否已定义」的裁剪）。
//   缓存条件: R(m) ∩ (path ∪ {m}) = ∅ ，即路径上没有任何宏可能影响 m 的展开结果。
//   理由: 展开 defs[m] 的过程中，被 `path` 检查到的标识符全部落在 R(m) 里，
//         所以只要 path 与 R(m) 不相交，结果就与 path 无关（也等价于 m 不自递归），
//         此时「m 单独展开的结果」可以按宏名缓存。
//   defs 一旦变化（任何 #define / #undef 行）⇒ reachCache 与 memo 整体作废。
#include <iostream>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <cstddef>

namespace {

typedef std::map<std::string, std::string> DefMap;

DefMap defs;                    // 当前有效宏
std::set<std::string> onPath;   // 当前展开路径（祖先链）上的宏名集合

// 以下两个缓存都只在 defs 不变时有效
std::map<std::string, std::set<std::string> > reachCache;  // 宏名 -> 可达宏集合
std::map<std::string, std::string> memo;                   // 宏名 -> 与路径无关的展开结果

bool identChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_';
}

std::string expandText(const std::string &s);
std::string expandMacro(const std::string &name);

// 计算 root 的可达集（迭代闭包，避免深递归）
void computeReach(const std::string &root) {
    std::set<std::string> res;
    std::vector<std::string> stack;
    std::set<std::string> seen;         // 已扫描过 content 的宏
    stack.push_back(root);
    seen.insert(root);
    while (!stack.empty()) {
        std::string cur = stack.back();
        stack.pop_back();
        DefMap::const_iterator it = defs.find(cur);
        if (it == defs.end()) continue;  // 未定义 => 不展开，无需深入
        const std::string &c = it->second;
        std::size_t i = 0, len = c.size();
        while (i < len) {
            if (identChar(c[i])) {
                std::size_t j = i;
                while (j < len && identChar(c[j])) ++j;
                std::string id = c.substr(i, j - i);
                i = j;
                res.insert(id);
                if (defs.find(id) != defs.end() && seen.find(id) == seen.end()) {
                    seen.insert(id);
                    stack.push_back(id);
                }
            } else {
                ++i;
            }
        }
    }
    reachCache[root] = res;
}

const std::set<std::string> &reachOf(const std::string &name) {
    std::map<std::string, std::set<std::string> >::const_iterator it = reachCache.find(name);
    if (it != reachCache.end()) return it->second;
    computeReach(name);
    return reachCache.find(name)->second;
}

// 展开一个已定义、且不在 onPath 上的宏
std::string expandMacro(const std::string &name) {
    const std::set<std::string> &R = reachOf(name);
    // cacheFree := R ∩ (onPath ∪ {name}) = ∅
    bool cacheFree = (R.find(name) == R.end());   // 自递归 => 结果依赖路径，不缓存
    if (cacheFree) {
        for (std::set<std::string>::const_iterator it = R.begin(); it != R.end(); ++it) {
            if (onPath.find(*it) != onPath.end()) { cacheFree = false; break; }
        }
    }
    if (cacheFree) {
        std::map<std::string, std::string>::const_iterator m = memo.find(name);
        if (m != memo.end()) return m->second;    // 命中：与路径无关，直接复用
    }
    onPath.insert(name);
    std::string res = expandText(defs.find(name)->second);
    onPath.erase(name);
    if (cacheFree) memo[name] = res;
    return res;
}

// 展开一段文本（路径 = 当前 onPath）
std::string expandText(const std::string &s) {
    std::string out;
    out.reserve(s.size() * 2 + 16);
    std::size_t i = 0, len = s.size();
    while (i < len) {
        if (identChar(s[i])) {
            std::size_t j = i;
            while (j < len && identChar(s[j])) ++j;
            std::string name = s.substr(i, j - i);
            i = j;
            if (defs.find(name) != defs.end() && onPath.find(name) == onPath.end()) {
                out += expandMacro(name);
            } else {
                out += name;                     // 未定义 或 在当前展开路径上 => 原样保留
            }
        } else {
            out += s[i++];
        }
    }
    return out;
}

void stripCR(std::string &s) {
    while (!s.empty() && (s[s.size() - 1] == '\r' || s[s.size() - 1] == '\n')) s.erase(s.size() - 1);
}

void trimRightSpaces(std::string &s) {
    while (!s.empty() && s[s.size() - 1] == ' ') s.erase(s.size() - 1);
}

void invalidateCaches() {
    reachCache.clear();
    memo.clear();
    onPath.clear();
}

}  // namespace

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
                std::size_t p = line.size() >= 8 ? 8 : line.size();   // 跳过 "#define "（防越界）
                std::size_t q = line.find(' ', p);
                std::string name, content;
                if (q == std::string::npos) { name = line.substr(p); content.clear(); }
                else { name = line.substr(p, q - p); content = line.substr(q + 1); }
                defs[name] = content;
                invalidateCaches();                                 // 定义变了，缓存作废
            } else if (line.size() >= 6 && line.compare(0, 6, "#undef") == 0) {
                std::string name = line.substr(line.size() >= 7 ? 7 : line.size());  // 跳过 "#undef "
                trimRightSpaces(name);
                defs.erase(name);
                invalidateCaches();                                 // 定义变了，缓存作废
            }
            buf.clear();                                            // 命令行输出空行
        } else {
            onPath.clear();
            buf = expandText(line);
        }
        std::cout << buf << '\n';
    }
    return 0;
}
