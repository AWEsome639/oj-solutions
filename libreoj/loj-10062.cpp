// LibreOJ #10062 「一本通 2.4 练习 5」病毒  (POI 2000)
// 题意：给定若干非空 01 病毒串（总长 <= 3e4），问是否存在无限长的 01 串，
//       不含任何病毒串作为子串。有则 TAK，否则 NIE。
//
// 做法：AC 自动机 + 危险节点剪枝 + 有向图判环。
//
// 自己推导（关键判定必须证）：
// 1) 转移的语义：把病毒串建成 Trie，补全 delta(v,c) 为「v 的标签接上 c 后，
//    最长的、且是某病毒串前缀的后缀」。这是标准的确定自动机（状态 = 病毒串的前缀）。
//    节点 v 危险 ⟺ 其标签以某个病毒串结尾，或 fail 链上存在这样的节点。
//    沿 fail 链下传标记后：一条读数路径安全 ⟺ 路径从不进入危险节点。
//    （进入某状态说明已读文本以该状态标签为后缀；标签含病毒 ⟺ 文本含病毒。）
// 2) 无限安全串存在 ⟺ 自动机里存在一个从根可达、且全部节点安全的环。
//    ⇐：沿安全路径走到环上，再无限绕环，得到无限安全串。
//    ⇒：无限安全串给出无限长的安全状态游走；状态数有限，必有状态重复，
//       重复段即一个可达的安全环（走重复段时的中间状态也都安全）。
// 3) 实现：从根做三色 DFS（0 未访问 / 1 在当前栈中 / 2 已完成），只走安全节点；
//    遇到颜色 1 的节点 = 回边 ⇒ 有环 ⇒ TAK；否则 NIE。
//    三色 DFS 只在「当前递归栈」上判环，不会把已完成的交叉边误判为环。
//    复杂度 O(总长度 * 2) 时间、O(总长度) 空间（状态数 = 前缀数 <= 总长 + 1）。
//
// 边界：n=0 时任意 0/1 无限串都安全 -> TAK；空病毒串不可能（题面非空），
//       但仍防御性地处理 danger[0]。不使用固定 3e4 常量截断（无 clamp），
//       数组随实际总长度增长；无移位，故无 int >> b 的 UB 风险。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<array<int, 2>> go(1, array<int, 2>{-1, -1});  // 转移（-1 = 待补全）
    vector<int> fail(1, 0);                               // 失配指针
    vector<char> danger(1, 0);                            // 危险节点标记

    auto newNode = [&]() -> int {
        go.push_back(array<int, 2>{-1, -1});
        fail.push_back(0);
        danger.push_back(0);
        return (int)go.size() - 1;
    };

    string s;
    for (int i = 0; i < n; ++i) {
        cin >> s;
        int v = 0;
        for (char c : s) {
            int b = c - '0';
            if (go[v][b] == -1) go[v][b] = newNode();
            v = go[v][b];
        }
        danger[v] = 1;  // 病毒串结尾
    }

    if (danger[0]) {  // 只有空病毒串才会发生；题面保证非空，留作防御
        cout << "NIE\n";
        return 0;
    }

    // BFS 建 fail 指针、补全转移、沿 fail 链下传危险标记。
    // 出队时 fail[v] 必已出队（深度更小），故 danger[fail[v]] 已是最终值。
    deque<int> q;
    for (int c = 0; c < 2; ++c) {
        int u = go[0][c];
        if (u == -1) {
            go[0][c] = 0;  // 根上缺边：读 c 后仍停在根
        } else {
            fail[u] = 0;
            q.push_back(u);
        }
    }
    while (!q.empty()) {
        int v = q.front();
        q.pop_front();
        if (danger[fail[v]]) danger[v] = 1;
        for (int c = 0; c < 2; ++c) {
            int u = go[v][c];
            if (u == -1) {
                go[v][c] = go[fail[v]][c];  // 沿 fail 链补全
            } else {
                fail[u] = go[fail[v]][c];
                q.push_back(u);
            }
        }
    }

    // 迭代式三色 DFS（避免递归深度 = O(总长) 时爆栈）。
    const int m = (int)go.size();
    vector<char> color(m, 0);  // 0/1/2
    vector<pair<int, unsigned char>> st;  // (节点, 下一个待扩展的字符下标)
    color[0] = 1;
    st.push_back(make_pair(0, (unsigned char)0));

    bool hasCycle = false;
    while (!st.empty()) {
        int v = st.back().first;
        unsigned char& k = st.back().second;
        if (k == 2) {
            color[v] = 2;
            st.pop_back();
            continue;
        }
        int u = go[v][k];
        ++k;
        if (danger[u]) continue;  // 危险节点整枝剪掉（含病毒的状态不能走）
        if (color[u] == 1) {      // 回边：当前栈上的节点被再次到达 => 环
            hasCycle = true;
            break;
        }
        if (color[u] == 0) {
            color[u] = 1;
            st.push_back(make_pair(u, (unsigned char)0));
        }
        // color[u] == 2：已完成的分支，不是环，忽略
    }

    cout << (hasCycle ? "TAK" : "NIE") << "\n";
    return 0;
}
