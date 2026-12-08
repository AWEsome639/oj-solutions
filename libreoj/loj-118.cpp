// LOJ-118 正则表达式
// 多组数据，读到 EOF；每组两行：非空正则表达式、非空小写字母串，长度均 <= 100。
// 语法：字母 a / 连接 ab / 或 a|b / 闭包 a* / 正闭包 a+ / 括号 (a)。
//       优先级：* + 最高，连接次之，| 最低；全部左结合。
// 做法：递归下降建 AST -> Thompson 构造 eps-NFA -> 位集模拟子集构造（含 eps 闭包）。
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <iostream>
using namespace std;

static const int MAXS = 4100;      // 状态数上限（|re| <= 100）
static const int MAXB = 4200;

struct NFA {
    // 边：每条边 (to, ch)，ch = -1 表示 eps
    int head[MAXS], nxt[MAXS * 4], to[MAXS * 4], chd[MAXS * 4], ecnt;
    int startE, endE, tot;
    void init() {
        memset(head, -1, sizeof(head));
        ecnt = 0;
        startE = endE = tot = 0;
    }
    int newNode() {
        int id = tot++;
        head[id] = -1;
        return id;
    }
    void addEdge(int u, int v, int ch) {
        to[ecnt] = v; chd[ecnt] = ch; nxt[ecnt] = head[u]; head[u] = ecnt++;
    }
};

static NFA nfa;
static string re;
static int pos;

struct Frag { int s, e; };

static Frag mkEps() {
    int a = nfa.newNode();
    Frag f; f.s = a; f.e = a;
    return f;
}
static Frag mkChar(char c) {
    int a = nfa.newNode(), b = nfa.newNode();
    Frag f; f.s = a; f.e = b;
    nfa.addEdge(a, b, c - 'a');
    return f;
}
static Frag mkConcat(Frag x, Frag y) {
    nfa.addEdge(x.e, y.s, -1);
    Frag f; f.s = x.s; f.e = y.e;
    return f;
}
static Frag mkAlt(Frag x, Frag y) {
    int a = nfa.newNode(), b = nfa.newNode();
    nfa.addEdge(a, x.s, -1);
    nfa.addEdge(a, y.s, -1);
    nfa.addEdge(x.e, b, -1);
    nfa.addEdge(y.e, b, -1);
    Frag f; f.s = a; f.e = b;
    return f;
}
static Frag mkStar(Frag x) {
    int a = nfa.newNode(), b = nfa.newNode();
    nfa.addEdge(a, x.s, -1);
    nfa.addEdge(a, b, -1);
    nfa.addEdge(x.e, x.s, -1);
    nfa.addEdge(x.e, b, -1);
    Frag f; f.s = a; f.e = b;
    return f;
}
static Frag mkPlus(Frag x) {
    // x+ = x x*：先走一遍 x，之后可在 a 处选择再走一遍或结束
    int a = nfa.newNode(), b = nfa.newNode();
    nfa.addEdge(x.e, a, -1);          // 走完一遍 x 到循环点
    nfa.addEdge(a, x.s, -1);          // 再来一遍
    nfa.addEdge(a, b, -1);            // 或者结束
    Frag f; f.s = x.s; f.e = b;
    return f;
}

static bool atEnd() { return pos >= (int)re.size(); }
static char peek() { return atEnd() ? '\0' : re[pos]; }

static Frag parseExpr();

static Frag parseAtom() {
    if (peek() == '(') {
        pos++;
        Frag f = parseExpr();
        if (peek() == ')') pos++;
        return f;
    }
    char c = re[pos++];
    return mkChar(c);
}

static Frag parseFactor() {
    Frag f = parseAtom();
    while (peek() == '*' || peek() == '+') {
        char op = re[pos++];
        f = (op == '*') ? mkStar(f) : mkPlus(f);
    }
    return f;
}

static Frag parseTerm() {
    if (atEnd() || peek() == '|' || peek() == ')') return mkEps();
    Frag f = parseFactor();
    while (!atEnd() && peek() != '|' && peek() != ')') {
        Frag g = parseFactor();
        f = mkConcat(f, g);
    }
    return f;
}

static Frag parseExpr() {
    Frag f = parseTerm();
    while (peek() == '|') {
        pos++;
        Frag g = parseTerm();
        f = mkAlt(f, g);
    }
    return f;
}

// ---------- 匹配 ----------
static unsigned long long curb[MAXB / 64 + 2], nxtb[MAXB / 64 + 2], visb[MAXB / 64 + 2];
static int stk[MAXS * 4];
static int nStates;

static inline void setbit(unsigned long long* b, int x) { b[x >> 6] |= 1ULL << (x & 63); }
static inline bool getbit(unsigned long long* b, int x) { return (b[x >> 6] >> (x & 63)) & 1ULL; }

static void epsClosure(unsigned long long* b) {
    int top = 0;
    // 把 b 中已置位的状态入栈
    for (int w = 0; w <= (nStates >> 6); w++) {
        unsigned long long x = b[w];
        while (x) {
            int t = __builtin_ctzll(x);
            x &= x - 1;
            stk[top++] = (w << 6) + t;
        }
    }
    while (top) {
        int u = stk[--top];
        for (int i = nfa.head[u]; i != -1; i = nfa.nxt[i]) {
            if (nfa.chd[i] == -1) {
                int v = nfa.to[i];
                if (!getbit(b, v)) {
                    setbit(b, v);
                    stk[top++] = v;
                }
            }
        }
    }
}

static bool doMatch(const string& s) {
    int ws = (nStates >> 6) + 1;
    for (int i = 0; i < ws; i++) curb[i] = 0;
    setbit(curb, nfa.startE);
    epsClosure(curb);
    for (int k = 0; k < (int)s.size(); k++) {
        int c = s[k] - 'a';
        for (int i = 0; i < ws; i++) nxtb[i] = 0;
        for (int w = 0; w < ws; w++) {
            unsigned long long x = curb[w];
            while (x) {
                int t = __builtin_ctzll(x);
                x &= x - 1;
                int u = (w << 6) + t;
                for (int e = nfa.head[u]; e != -1; e = nfa.nxt[e]) {
                    if (nfa.chd[e] == c) setbit(nxtb, nfa.to[e]);
                }
            }
        }
        for (int i = 0; i < ws; i++) curb[i] = nxtb[i];
        epsClosure(curb);
        bool any = false;
        for (int i = 0; i < ws; i++) if (curb[i]) { any = true; break; }
        if (!any) return false;
    }
    return getbit(curb, nfa.endE);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line1, line2;
    while (true) {
        // 读正则表达式行（跳过空行）
        do {
            if (!getline(cin, line1)) return 0;
            while (!line1.empty() && (line1.back() == '\r' || line1.back() == ' ')) line1.pop_back();
        } while (line1.empty());
        if (!getline(cin, line2)) return 0;
        while (!line2.empty() && (line2.back() == '\r' || line2.back() == ' ')) line2.pop_back();

        re = line1;
        pos = 0;
        nfa.init();
        Frag f = parseExpr();
        nfa.startE = f.s;
        nfa.endE = f.e;
        nStates = nfa.tot;
        if (nStates > MAXB) nStates = MAXB - 1;

        printf("%s\n", doMatch(line2) ? "Yes" : "No");
    }
    return 0;
}
