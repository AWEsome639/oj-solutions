// LibreOJ #10052 「一本通 2.3 练习 1」Immediate Decodability
// 原题：ACM Pacific NW Region 1998 / UVa 644
//
// 题意：多组数据，每组给出若干仅含 '0'/'1' 的数字串，以单独的 "9" 结束该组，
//       读到 EOF 为止。若组内存在一个串是另一个串的前缀（相同串也视为前缀），
//       输出 "Set t is not immediately decodable"，否则输出
//       "Set t is immediately decodable"，t 为从 1 开始的组号。
//
// 做法：对每组建一棵 0/1 Trie，边插入边判冲突：
//   1) 插入途中经过某个已标记终点的结点  -> 已有串是当前串的前缀；
//   2) 插入结束所落的结点已被标记终点      -> 当前串与已有串相同；
//   3) 插入结束所落的结点还有儿子          -> 当前串是某个已有串的前缀。
//   任一条成立即该组不可即时译码。复杂度 O(每组总字符数)，空间同阶。

#include <iostream>
#include <string>
#include <vector>
#include <cstddef>

struct Trie {
    struct Node {
        int child[2];
        bool terminal;
        Node() : terminal(false) {
            child[0] = -1;
            child[1] = -1;
        }
    };

    std::vector<Node> nodes;

    Trie() {
        // 每组至多 8 个、每个至多 10 bit ⇒ 结点数 <= 81，预留后 clear() 复用容量，
        // 组间不再发生堆分配（超出时 vector 仍能自行扩容，不会越界）。
        nodes.reserve(128);
        nodes.push_back(Node());
    }

    void clear() {
        nodes.clear();
        nodes.push_back(Node());
    }

    // 插入一个 0/1 串；若与已插入的串构成前缀关系（含完全相同）则返回 true。
    bool insert(const std::string &code) {
        int cur = 0;          // 根结点下标为 0
        bool conflict = false;

        for (std::size_t i = 0; i < code.size(); ++i) {
            if (nodes[cur].terminal) {
                conflict = true;   // 情形 1：已有串在此处结束，它是 code 的前缀
            }
            int b = (code[i] == '1') ? 1 : 0;
            if (nodes[cur].child[b] == -1) {
                nodes.push_back(Node());
                nodes[cur].child[b] = static_cast<int>(nodes.size()) - 1;
            }
            cur = nodes[cur].child[b];
        }

        if (nodes[cur].terminal) {
            conflict = true;       // 情形 2：同一串已经出现过
        }
        if (nodes[cur].child[0] != -1 || nodes[cur].child[1] != -1) {
            conflict = true;       // 情形 3：code 是某个已有串的前缀
        }

        nodes[cur].terminal = true;
        return conflict;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);

    Trie trie;
    std::string s;
    int setIndex = 0;
    int codeCount = 0;
    bool notDecodable = false;
    bool firstLine = true;      // 首行前不加换行，末行后不留换行

    while (std::cin >> s) {
        // 防御：万一输入带 CRLF，去掉行尾的 '\r'
        while (!s.empty() && s[s.size() - 1] == '\r') {
            s.erase(s.size() - 1);
        }

        if (s == "9") {                     // 本组结束
            if (codeCount == 0) {           // 空组：不计编号（正常数据不会出现）
                continue;
            }
            ++setIndex;
            if (firstLine) {
                firstLine = false;
            } else {
                std::cout << '\n';
            }
            std::cout << "Set " << setIndex << " is "
                      << (notDecodable ? "not immediately decodable"
                                       : "immediately decodable");
            trie.clear();
            codeCount = 0;
            notDecodable = false;
            continue;
        }

        ++codeCount;
        if (trie.insert(s)) {
            notDecodable = true;
        }
    }

    std::cout.flush();
    return 0;
}
