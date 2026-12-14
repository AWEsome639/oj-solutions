// P1335 [NOI2013] 小 Q 的修炼
//
// 原题是「提交答案型」（10 个 train*.in 各自交 .out，由 checker 按成就值给分）。
// 本题在 Hydro 上是同一份剧本格式，所以这里给的是一个**通用求解器**：
// 读入任意一份剧本，输出一条合法（能正常结束、行数严格等于遇到的选择跳转数、
// 执行不超过 1e6 行）且成就值尽量高的选择序列。
//
// 算法（四种手段按代价递增，总时长受 TIME_BUDGET_MS 约束）：
//   1) 精确模拟器：超 1e6 步 ⇒ BudgetExceeded，该路径作废（绝不 clamp）
//   2) 四条确定性基线：全 1 / 全 2 / 偏向小行号 / 偏向大行号
//   3) 束搜索：状态 = (pos, 变量快照, 选择历史)，每个 s 事件分叉两支；
//      按「当前成就值」排序保留前 W 条；同层按 (pos, vars) 的 64 位哈希去重。
//      选择序列用「历史链表 + 竞技场」存（父子指针），避免每条状态各拷一份序列。
//   4) 时间不够走完全程时，取束里成就值最高的状态，用四条基线策略贪心补全成合法解。
//
// 编译：g++ -O2 -std=c++14 -Wall -Wextra -o h1335 h1335.cpp
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cctype>
#include <climits>
#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <chrono>

using namespace std;

static const long long STEP_CAP = 1000000;    // 题面：执行超过 1e6 行剧本得 0 分
static const long long MAX_DEPTH = 200000;    // 最多分叉层数
static const size_t ARENA_CAP = 3000000;      // 历史链表节点上限（约 24 MB）

struct BudgetExceeded {};  // 步数超预算：该路径作废（绝不 clamp）

struct Quantity {
    bool isVar = false;
    long long c = 0;
    int v = 0;
};

struct Event {
    char type = 'n';   // 'n' 普通, 's' 选择跳转, 'i' 条件跳转
    int dst = 0;       // 普通事件的目标变量
    bool sub = false;
    Quantity q;
    int ja = 0, jb = 0;
    Quantity q1, q2;
    int t1 = 0, t2 = 0;
};

struct Script {
    int n = 0, m = 0;
    vector<Event> ev;  // 1..n
};

static bool readQuantity(istringstream &ss, Quantity &q) {
    string kind;
    if (!(ss >> kind)) return false;
    q.isVar = (kind == "v");
    if (q.isVar) {
        int id = 0;
        if (!(ss >> id)) return false;
        q.v = id;
        q.c = 0;
    } else {
        if (!(ss >> q.c)) return false;
        q.v = 0;
    }
    return true;
}

static Event parseLine(const string &line) {
    Event e;
    istringstream ss(line);
    string head;
    if (!(ss >> head)) return e;
    if (head == "v") {
        e.type = 'n';
        string op;
        ss >> e.dst >> op;
        e.sub = (op == "-");
        readQuantity(ss, e.q);
    } else if (head == "s") {
        e.type = 's';
        ss >> e.ja >> e.jb;
    } else if (head == "i") {
        e.type = 'i';
        readQuantity(ss, e.q1);
        readQuantity(ss, e.q2);
        ss >> e.t1 >> e.t2;
    }
    return e;
}

static Script readScript(istream &in) {
    Script s;
    if (!(in >> s.n >> s.m)) { s.n = 0; s.m = 0; return s; }
    s.ev.assign((size_t)s.n + 1, Event());
    string line;
    getline(in, line);
    for (int i = 1; i <= s.n; ++i) {
        string cur;
        while (getline(in, cur)) {
            bool blank = true;
            for (size_t k = 0; k < cur.size(); ++k) {
                if (!isspace((unsigned char)cur[k])) { blank = false; break; }
            }
            if (!blank) break;
        }
        s.ev[(size_t)i] = parseLine(cur);
    }
    return s;
}

// 选择历史：竞技场里的一串父子指针，末端下标即完整序列
struct HistNode {
    int parent;
    char c;
};

struct State {
    long long pos = 1;
    vector<long long> var;
    int hist = -1;
    long long steps = 0;
    bool dead = false;
    bool terminal = false;
    long long score = LLONG_MIN;
};

static void advance(const Script &sc, State &st) {
    try {
        while (st.pos >= 1 && st.pos <= sc.n) {
            if (++st.steps > STEP_CAP) throw BudgetExceeded();
            const Event &e = sc.ev[(size_t)st.pos];
            if (e.type == 'n') {
                if (e.dst < 1 || e.dst > sc.m) throw BudgetExceeded();  // 非法剧本
                long long d = e.q.isVar ? st.var[(size_t)e.q.v] : e.q.c;
                if (e.sub) st.var[(size_t)e.dst] -= d;
                else st.var[(size_t)e.dst] += d;
                st.pos += 1;
            } else if (e.type == 'i') {
                long long a = e.q1.isVar ? st.var[(size_t)e.q1.v] : e.q1.c;
                long long b = e.q2.isVar ? st.var[(size_t)e.q2.v] : e.q2.c;
                st.pos = (a < b) ? e.t1 : e.t2;
            } else {  // 's'：停在选择点
                st.score = st.var[1];  // 中间状态启发值 = 当前成就值
                return;
            }
        }
        st.terminal = true;
        st.score = st.var[1];
    } catch (const BudgetExceeded &) {
        st.dead = true;
        st.terminal = false;
        st.score = LLONG_MIN;
    }
}

static uint64_t hashState(const State &st) {
    uint64_t h = 1469598103934665603ULL;
    h ^= (uint64_t)st.pos + 0x9E3779B97F4A7C15ULL;
    h *= 1099511628211ULL;
    for (size_t i = 1; i < st.var.size(); ++i) {
        h ^= (uint64_t)st.var[i];
        h *= 1099511628211ULL;
    }
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Script sc = readScript(cin);
    if (sc.n <= 0) return 0;

    auto t0 = chrono::steady_clock::now();
    auto elapsedMs = [&]() -> long long {
        return chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
    };
    const long long TIME_BUDGET_MS = 700;  // 题面时限 1000ms，留 300ms 输出

    vector<HistNode> arena;
    arena.reserve(1024);

    auto freshState = [&]() {
        State st;
        st.var.assign((size_t)max(sc.m, 1) + 1, 0);
        return st;
    };
    auto pushChoice = [&](State &st, char c) -> bool {
        if (arena.size() >= ARENA_CAP) return false;
        HistNode nd;
        nd.parent = st.hist;
        nd.c = c;
        arena.push_back(nd);
        st.hist = (int)arena.size() - 1;
        return true;
    };
    auto materialize = [&](int hist) {
        vector<char> out;
        while (hist >= 0) {
            out.push_back(arena[(size_t)hist].c);
            hist = arena[(size_t)hist].parent;
        }
        reverse(out.begin(), out.end());
        return out;
    };

    State best;
    best.terminal = false;

    auto consider = [&](const State &st) {
        if (st.terminal && (!best.terminal || st.score > best.score)) best = st;
    };

    // 从一个（可能未完成的）状态出发，用指定策略一路走到底
    auto completeGreedy = [&](State st, int mode) -> State {
        long long guard = 0;
        while (!st.terminal && !st.dead) {
            if (st.pos < 1 || st.pos > sc.n) { st.dead = true; break; }
            const Event &e = sc.ev[(size_t)st.pos];
            if (e.type != 's') { st.dead = true; break; }
            char c;
            if (mode == 0) c = '1';
            else if (mode == 1) c = '2';
            else if (mode == 2) c = (e.ja <= e.jb) ? '1' : '2';
            else c = (e.ja >= e.jb) ? '1' : '2';
            if (!pushChoice(st, c)) { st.dead = true; break; }
            st.pos = (c == '1') ? e.ja : e.jb;
            if (++guard > MAX_DEPTH) { st.dead = true; break; }
            advance(sc, st);
        }
        return st;
    };

    // 1) 四条确定性基线
    for (int mode = 0; mode < 4; ++mode) {
        State st = freshState();
        advance(sc, st);
        st = completeGreedy(std::move(st), mode);
        consider(st);
    }

    // 2) 束搜索，束宽随规模自适应（总推进量大致受控）
    size_t beamWidth = 192;
    if (sc.n > 400) {
        long long est = 4000000LL / (long long)sc.n;  // 每层可负担的状态数
        if (est < 8) est = 8;
        if ((size_t)est < beamWidth) beamWidth = (size_t)est;
    }
    vector<State> beam;
    {
        State st = freshState();
        advance(sc, st);
        if (st.terminal) consider(st);
        else if (!st.dead) beam.push_back(std::move(st));
    }
    for (long long depth = 0; depth < MAX_DEPTH && !beam.empty(); ++depth) {
        if (elapsedMs() > TIME_BUDGET_MS) break;
        if (arena.size() >= ARENA_CAP) break;
        vector<State> next;
        next.reserve(beam.size() * 2);
        unordered_set<uint64_t> seen;
        seen.reserve(beam.size() * 2 + 16);
        for (size_t i = 0; i < beam.size(); ++i) {
            const State &s = beam[i];
            if (s.dead || s.terminal) continue;
            if (s.pos < 1 || s.pos > sc.n) continue;
            const Event &e = sc.ev[(size_t)s.pos];
            if (e.type != 's') continue;
            for (int which = 0; which < 2; ++which) {
                char c = (which == 0) ? '1' : '2';
                State ch = s;
                if (!pushChoice(ch, c)) continue;
                ch.pos = (c == '1') ? e.ja : e.jb;
                advance(sc, ch);
                if (ch.terminal) { consider(ch); continue; }
                if (ch.dead) continue;
                uint64_t h = hashState(ch);
                if (!seen.insert(h).second) continue;  // 同层去重（原地绕圈）
                next.push_back(std::move(ch));
            }
        }
        if (next.size() > beamWidth) {
            nth_element(next.begin(), next.begin() + (long long)beamWidth, next.end(),
                        [](const State &a, const State &b) { return a.score > b.score; });
            next.resize(beamWidth);
        }
        beam.swap(next);
    }

    // 3) 没走完全程：拿束里最好的半成品，四条策略各补全一次
    if (!beam.empty() && elapsedMs() <= TIME_BUDGET_MS + 60) {
        size_t bi = 0;
        for (size_t i = 1; i < beam.size(); ++i) {
            if (beam[i].score > beam[bi].score) bi = i;
        }
        for (int mode = 0; mode < 4; ++mode) {
            State st = completeGreedy(beam[bi], mode);
            consider(st);
        }
    }

    if (!best.terminal) {
        // 一条合法路径都没找到（剧本本身可能无终止解）：输出全 1 策略的尝试结果，
        // 不静默编造、不 clamp，让判题器看到真实的失败。
        State st = freshState();
        advance(sc, st);
        st = completeGreedy(std::move(st), 0);
        vector<char> seq = materialize(st.hist);
        for (size_t i = 0; i < seq.size(); ++i) { putchar(seq[i]); putchar('\n'); }
        return 0;
    }

    vector<char> seq = materialize(best.hist);
    for (size_t i = 0; i < seq.size(); ++i) { putchar(seq[i]); putchar('\n'); }
    return 0;
}
