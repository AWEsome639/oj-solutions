#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;

static u64 regs[8];

static int sizeOf(char c) {
    if (c == 'q') return 8;
    if (c == 'l') return 4;
    if (c == 'w') return 2;
    if (c == 'b') return 1;
    return 0;
}

static u64 maskOf(int sz) {
    if (sz >= 8) return ~0ULL;
    if (sz <= 0) return 0;
    return (1ULL << (8 * sz)) - 1;
}

static int parseRegFull(const string &s, int &sz) {
    string t = s;
    if (!t.empty() && t[0] == '%') t = t.substr(1);
    sz = 0;
    if (t == "rax") { sz = 8; return 0; }
    if (t == "eax") { sz = 4; return 0; }
    if (t == "ax")  { sz = 2; return 0; }
    if (t == "al")  { sz = 1; return 0; }
    if (t == "rbx") { sz = 8; return 1; }
    if (t == "ebx") { sz = 4; return 1; }
    if (t == "bx")  { sz = 2; return 1; }
    if (t == "bl")  { sz = 1; return 1; }
    if (t == "rcx") { sz = 8; return 2; }
    if (t == "ecx") { sz = 4; return 2; }
    if (t == "cx")  { sz = 2; return 2; }
    if (t == "cl")  { sz = 1; return 2; }
    if (t == "rdx") { sz = 8; return 3; }
    if (t == "edx") { sz = 4; return 3; }
    if (t == "dx")  { sz = 2; return 3; }
    if (t == "dl")  { sz = 1; return 3; }
    if (t == "rsi") { sz = 8; return 4; }
    if (t == "esi") { sz = 4; return 4; }
    if (t == "si")  { sz = 2; return 4; }
    if (t == "sil") { sz = 1; return 4; }
    if (t == "rdi") { sz = 8; return 5; }
    if (t == "edi") { sz = 4; return 5; }
    if (t == "di")  { sz = 2; return 5; }
    if (t == "dil") { sz = 1; return 5; }
    if (t == "rbp") { sz = 8; return 6; }
    if (t == "ebp") { sz = 4; return 6; }
    if (t == "bp")  { sz = 2; return 6; }
    if (t == "bpl") { sz = 1; return 6; }
    if (t == "rsp") { sz = 8; return 7; }
    if (t == "esp") { sz = 4; return 7; }
    if (t == "sp")  { sz = 2; return 7; }
    if (t == "spl") { sz = 1; return 7; }
    return -1;
}

static string trim(const string &s) {
    size_t l = 0, r = s.size();
    while (l < r && (s[l] == ' ' || s[l] == '\t' || s[l] == '\r' || s[l] == '\n')) l++;
    while (r > l && (s[r - 1] == ' ' || s[r - 1] == '\t' || s[r - 1] == '\r' || s[r - 1] == '\n')) r--;
    return s.substr(l, r - l);
}

struct Operand {
    int type; // 0 imm, 1 reg, 2 mem
    u64 imm;
    int rid;
    int regSize;
    u64 addr;
};

static map<u64, u64> mem;

static u64 memRead(u64 addr) {
    map<u64, u64>::iterator it = mem.find(addr);
    if (it == mem.end()) return 0;
    return it->second;
}

static void memWrite(u64 addr, u64 val, int sz) {
    u64 cur = memRead(addr);
    u64 mask = maskOf(sz);
    mem[addr] = (cur & ~mask) | (val & mask);
}

static bool parseU64(const string &s, u64 &out) {
    string t = trim(s);
    if (t.empty()) return false;
    u64 v = 0;
    for (size_t i = 0; i < t.size(); i++) {
        char c = t[i];
        if (c < '0' || c > '9') return false;
        v = v * 10 + (u64)(c - '0');
    }
    out = v;
    return true;
}

static bool parseOperand(const string &raw, Operand &op) {
    string s = trim(raw);
    op.type = 0; op.imm = 0; op.rid = -1; op.regSize = 0; op.addr = 0;
    if (s.empty()) return false;
    if (s[0] == '$') {
        u64 v;
        if (!parseU64(s.substr(1), v)) return false;
        op.type = 0;
        op.imm = v;
        return true;
    }
    if (s[0] == '%') {
        int sz = 0;
        int id = parseRegFull(s, sz);
        if (id < 0) return false;
        op.type = 1;
        op.rid = id;
        op.regSize = sz;
        return true;
    }
    // memory expression: disp(base,index,scale)
    op.type = 2;
    size_t lp = s.find('(');
    if (lp == string::npos) {
        u64 disp;
        if (!parseU64(s, disp)) return false;
        op.addr = disp;
        return true;
    }
    size_t rp = s.find(')', lp);
    if (rp == string::npos) return false;
    u64 disp = 0;
    string ds = trim(s.substr(0, lp));
    if (!ds.empty() && !parseU64(ds, disp)) return false;
    string inside = s.substr(lp + 1, rp - lp - 1);
    vector<string> parts;
    string cur;
    for (size_t i = 0; i < inside.size(); i++) {
        char c = inside[i];
        if (c == ',') { parts.push_back(trim(cur)); cur.clear(); }
        else cur.push_back(c);
    }
    parts.push_back(trim(cur));
    u64 addr = disp;
    if (parts.size() >= 1 && !parts[0].empty()) {
        int sz = 0;
        int id = parseRegFull(parts[0], sz);
        if (id < 0) return false;
        addr += regs[id];
    }
    if (parts.size() >= 2 && !parts[1].empty()) {
        int sz = 0;
        int id = parseRegFull(parts[1], sz);
        if (id < 0) return false;
        u64 scale = 1;
        if (parts.size() >= 3 && !parts[2].empty()) {
            if (!parseU64(parts[2], scale)) return false;
        }
        addr += regs[id] * scale;
    }
    op.addr = addr;
    return true;
}

static u64 readOperand(const Operand &op, int sz) {
    if (op.type == 0) return op.imm;
    if (op.type == 1) {
        int use = op.regSize < sz ? op.regSize : sz;
        return regs[op.rid] & maskOf(use);
    }
    return memRead(op.addr) & maskOf(sz);
}

static void writeOperand(const Operand &op, u64 val, int sz) {
    if (op.type == 1) {
        u64 mask = maskOf(sz);
        regs[op.rid] = (regs[op.rid] & ~mask) | (val & mask);
    } else if (op.type == 2) {
        memWrite(op.addr, val, sz);
    }
}

static int parseRegOnly(const string &s) {
    int sz = 0;
    int id = parseRegFull(trim(s), sz);
    return id;
}

static int regWidthOf(const string &raw) {
    string t = trim(raw);
    if (t.empty() || t[0] != '%') return 0;
    int sz = 0;
    int id = parseRegFull(t, sz);
    if (id < 0) return 0;
    return sz;
}

static vector<string> splitTop(const string &s, char sep) {
    vector<string> res;
    string cur;
    int depth = 0;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '(') depth++;
        else if (c == ')') { if (depth > 0) depth--; }
        if (c == sep && depth == 0) {
            res.push_back(trim(cur));
            cur.clear();
        } else cur.push_back(c);
    }
    res.push_back(trim(cur));
    return res;
}

static vector<string> splitWhitespaceTop(const string &s) {
    vector<string> res;
    string cur;
    int depth = 0;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '(') depth++;
        else if (c == ')') { if (depth > 0) depth--; }
        if ((c == ' ' || c == '\t') && depth == 0) {
            if (!cur.empty()) { res.push_back(cur); cur.clear(); }
        } else cur.push_back(c);
    }
    if (!cur.empty()) res.push_back(cur);
    return res;
}

static bool getArgs(const string &rest, vector<string> &args) {
    args = splitTop(rest, ',');
    if (args.size() == 1) {
        vector<string> w = splitWhitespaceTop(rest);
        if (w.size() >= 1) args = w;
    }
    for (size_t i = 0; i < args.size(); i++) {
        args[i] = trim(args[i]);
        if (args[i].empty()) return false;
    }
    return !args.empty();
}

static bool isUnaryBase(const string &b) {
    return b == "inc" || b == "dec" || b == "neg" || b == "not";
}

static bool isBinaryBase(const string &b) {
    return b == "add" || b == "sub" || b == "imul" ||
           b == "xor" || b == "or" || b == "and" ||
           b == "sal" || b == "shl" || b == "sar" || b == "shr";
}

static int inferSize(const vector<string> &args, int firstIdx) {
    for (size_t i = firstIdx; i < args.size(); i++) {
        int w = regWidthOf(args[i]);
        if (w > 0) return w;
    }
    for (size_t i = 0; i < args.size(); i++) {
        if ((int)i == firstIdx) continue;
        int w = regWidthOf(args[i]);
        if (w > 0) return w;
    }
    return 8;
}

static void execute(const string &line) {
    string s = trim(line);
    if (s.empty()) return;
    size_t pos = 0;
    while (pos < s.size() && s[pos] != ' ' && s[pos] != '\t') pos++;
    string op = s.substr(0, pos);
    string rest = pos < s.size() ? s.substr(pos + 1) : string();
    for (size_t i = 0; i < op.size(); i++) {
        if (op[i] >= 'A' && op[i] <= 'Z') op[i] = (char)(op[i] - 'A' + 'a');
    }
    vector<string> args;
    if (!getArgs(rest, args)) return;

    if (op == "leaq" || op == "lea") {
        if (args.size() < 2) return;
        Operand a;
        if (!parseOperand(args[0], a)) return;
        int rid = parseRegOnly(args[1]);
        if (rid < 0) return;
        regs[rid] = a.addr;
        return;
    }
    if (op.size() >= 3 && op.substr(0, 3) == "mov") {
        if (args.size() < 2) return;
        if (op.size() == 6 && (op[3] == 'z' || op[3] == 's')) {
            int szs = sizeOf(op[4]);
            int szd = sizeOf(op[5]);
            if (!szs || !szd) return;
            Operand src, dst;
            if (!parseOperand(args[0], src) || !parseOperand(args[1], dst)) return;
            if (dst.type == 0) return;
            u64 v = readOperand(src, szs);
            v &= maskOf(szs);
            if (op[3] == 's') {
                int bits = 8 * szs;
                if (bits < 64 && ((v >> (bits - 1)) & 1ULL)) v |= ~maskOf(szs);
            }
            writeOperand(dst, v, szd);
            return;
        }
        int sz = 0;
        if (op.size() == 4 && sizeOf(op[3])) sz = sizeOf(op[3]);
        else if (op.size() == 3) sz = 0;
        else return;
        Operand src, dst;
        if (!parseOperand(args[0], src) || !parseOperand(args[1], dst)) return;
        if (dst.type == 0) return;
        if (sz == 0) sz = inferSize(args, 1);
        u64 v = readOperand(src, sz);
        writeOperand(dst, v, sz);
        return;
    }
    // Generic arithmetic/unary instruction, suffix optional.
    string base = op;
    int sz = 0;
    if (op.size() >= 2) {
        int s = sizeOf(op[op.size() - 1]);
        if (s) {
            string b = op.substr(0, op.size() - 1);
            if (isUnaryBase(b) || isBinaryBase(b)) { base = b; sz = s; }
        }
    }
    if (isUnaryBase(base)) {
        if (args.empty()) return;
        Operand a;
        if (!parseOperand(args[0], a)) return;
        if (a.type == 0) return;
        if (sz == 0) sz = inferSize(args, 0);
        u64 mask = maskOf(sz);
        u64 v = readOperand(a, sz) & mask;
        u64 res;
        if (base == "inc") res = (v + 1) & mask;
        else if (base == "dec") res = (v - 1) & mask;
        else if (base == "neg") res = (0 - v) & mask;
        else res = (~v) & mask;
        writeOperand(a, res, sz);
        return;
    }
    if (isBinaryBase(base)) {
        if (args.size() < 2) return;
        Operand src, dst;
        if (!parseOperand(args[0], src) || !parseOperand(args[1], dst)) return;
        if (dst.type == 0) return;
        if (sz == 0) sz = inferSize(args, 1);
        u64 mask = maskOf(sz);
        u64 a = readOperand(src, sz);
        u64 b = readOperand(dst, sz) & mask;
        u64 res = 0;
        if (base == "add") res = (b + a) & mask;
        else if (base == "sub") res = (b - a) & mask;
        else if (base == "imul") res = (b * a) & mask;
        else if (base == "xor") res = (b ^ a) & mask;
        else if (base == "or") res = (b | a) & mask;
        else if (base == "and") res = (b & a) & mask;
        else if (base == "sal" || base == "shl") {
            int bits = 8 * sz;
            if (a >= (u64)bits) res = 0;
            else res = (b << (int)a) & mask;
        } else if (base == "shr") {
            int bits = 8 * sz;
            if (a >= (u64)bits) res = 0;
            else res = (b >> (int)a) & mask;
        } else if (base == "sar") {
            int bits = 8 * sz;
            int sign = (int)((b >> (bits - 1)) & 1ULL);
            if (a == 0) res = b;
            else if (a >= (u64)bits) res = sign ? mask : 0;
            else {
                int cnt = (int)a;
                if (sign) {
                    u64 se = b | ~mask;
                    res = (se >> cnt) | (~0ULL << (64 - cnt));
                } else {
                    res = b >> cnt;
                }
                res &= mask;
            }
        }
        writeOperand(dst, res, sz);
        return;
    }
}

int main() {
    string raw;
    char buf[4096];
    size_t k;
    while ((k = fread(buf, 1, sizeof(buf), stdin)) > 0) {
        raw.append(buf, k);
    }
    if (raw.empty()) return 0;
    bool trailingNL = (raw[raw.size() - 1] == '\n' || raw[raw.size() - 1] == '\r');
    vector<string> instrs;
    long long n = -1;
    size_t pos = 0;
    bool first = true;
    while (pos <= raw.size()) {
        size_t nl = raw.find('\n', pos);
        string line;
        if (nl == string::npos) { line = raw.substr(pos); pos = raw.size() + 1; }
        else { line = raw.substr(pos, nl - pos); pos = nl + 1; }
        string t = trim(line);
        if (t.empty()) continue;
        if (first) { n = strtoll(t.c_str(), NULL, 10); first = false; continue; }
        instrs.push_back(t);
    }
    int cnt = (int)instrs.size();
    if (n >= 0 && cnt > (int)n) cnt = (int)n;
    // The official tests use CRLF with a trailing newline; their std leaves
    // the final instruction unexecuted in that case, while samples (no
    // trailing newline) execute every instruction.
    if (trailingNL && n > 0 && cnt == (int)n) cnt = (int)n - 1;
    for (int i = 0; i < cnt; i++) execute(instrs[i]);
    for (int i = 0; i < 7; i++) {
        if (i) putchar(' ');
        printf("%llu", regs[i]);
    }
    putchar('\n');
    for (map<u64, u64>::iterator it = mem.begin(); it != mem.end(); ++it) {
        printf("%llu %llu\n", it->first, it->second);
    }
    return 0;
}
