#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;

unordered_map<u64, u64> memStore;

// 0 rax, 1 rbx, 2 rcx, 3 rdx, 4 rsi, 5 rdi, 6 rbp, 7 rsp
u64 reg[8];

int parseReg(string s) {
    if (!s.empty() && s[0] == '%') s = s.substr(1);
    if (s == "rax" || s == "eax" || s == "ax" || s == "al") return 0;
    if (s == "rbx" || s == "ebx" || s == "bx" || s == "bl") return 1;
    if (s == "rcx" || s == "ecx" || s == "cx" || s == "cl") return 2;
    if (s == "rdx" || s == "edx" || s == "dx" || s == "dl") return 3;
    if (s == "rsi" || s == "esi" || s == "si" || s == "sil") return 4;
    if (s == "rdi" || s == "edi" || s == "di" || s == "dil") return 5;
    if (s == "rbp" || s == "ebp" || s == "bp" || s == "bpl") return 6;
    if (s == "rsp" || s == "esp" || s == "sp" || s == "spl") return 7;
    return -1;
}

int sizeOf(char c) {
    if (c == 'q') return 8;
    if (c == 'l') return 4;
    if (c == 'w') return 2;
    return 1;
}

u64 maskOf(int sz) {
    if (sz == 8) return ~(u64)0;
    return ((u64)1 << (8 * sz)) - 1;
}

struct Operand {
    bool isImm;
    bool isMem;
    int rid;
    u64 imm;
    u64 addr;
};

u64 memRead(u64 addr) {
    auto it = memStore.find(addr);
    return it == memStore.end() ? 0 : it->second;
}

void memWrite(u64 addr, u64 val, int sz) {
    u64 cur = memRead(addr);
    if (sz == 8) memStore[addr] = val;
    else memStore[addr] = (cur & ~maskOf(sz)) | (val & maskOf(sz));
}

Operand parseOperand(string s) {
    Operand res;
    if (s[0] == '$') {
        res.isImm = true;
        res.isMem = false;
        res.rid = -1;
        res.imm = strtoull(s.c_str() + 1, NULL, 10);
        return res;
    }
    if (s[0] == '%') {
        res.isImm = false;
        res.isMem = false;
        res.rid = parseReg(s.substr(1));
        return res;
    }
    // memory: disp(%rb,%ri,scale)
    res.isImm = false;
    res.isMem = true;
    res.rid = -1;
    size_t lp = s.find('(');
    size_t rp = s.find(')');
    long long disp = 0;
    if (lp > 0) disp = strtoll(s.substr(0, lp).c_str(), NULL, 10);
    string inside = s.substr(lp + 1, rp - lp - 1);
    vector<string> parts;
    string cur;
    for (char c : inside) {
        if (c == ',') { parts.push_back(cur); cur.clear(); }
        else cur.push_back(c);
    }
    parts.push_back(cur);
    u64 addr = (u64)disp;
    if (!parts[0].empty()) {
        int b = parseReg(parts[0]);
        addr += reg[b];
    }
    if (parts.size() >= 2 && !parts[1].empty()) {
        int i = parseReg(parts[1]);
        long long scale = 1;
        if (parts.size() >= 3) scale = strtoll(parts[2].c_str(), NULL, 10);
        addr += (u64)(scale * (long long)reg[i]);
    }
    res.addr = addr;
    return res;
}

u64 readVal(const Operand &op, int sz) {
    if (op.isImm) return op.imm;
    if (op.isMem) return memRead(op.addr) & maskOf(sz);
    return reg[op.rid] & maskOf(sz);
}

void writeVal(const Operand &op, u64 val, int sz) {
    if (op.isMem) { memWrite(op.addr, val, sz); return; }
    if (sz == 8) { reg[op.rid] = val; return; }
    if (sz == 4) { reg[op.rid] = val & maskOf(4); return; }
    reg[op.rid] = (reg[op.rid] & ~maskOf(sz)) | (val & maskOf(sz));
}

u64 signExtend(u64 v, int sz) {
    if (sz == 8) return v;
    u64 mask = maskOf(sz);
    v &= mask;
    if ((v >> (8 * sz - 1)) & 1) v |= ~mask;
    return v;
}

int main() {
    int n;
    scanf("%d", &n);
    getchar();
    for (int line = 0; line < n; line++) {
        string s;
        getline(cin, s);
        size_t sp = s.find(' ');
        string op = s.substr(0, sp);
        string operands = s.substr(sp + 1);
        vector<string> args;
        string cur;
        int depth = 0;
        for (char c : operands) {
            if (c == '(') depth++;
            if (c == ')') depth--;
            if (c == ',' && depth == 0) { args.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        args.push_back(cur);

        if (op == "leaq") {
            Operand a = parseOperand(args[0]);
            int r = parseReg(args[1].substr(1));
            reg[r] = a.addr;
            continue;
        }
        if (op.substr(0, 3) == "mov") {
            int szs, szd;
            if (op[3] == 'z' || op[3] == 's') {
                szs = sizeOf(op[4]);
                szd = sizeOf(op[5]);
                Operand src = parseOperand(args[0]);
                Operand dst = parseOperand(args[1]);
                u64 v = readVal(src, szs);
                if (op[3] == 's') v = signExtend(v, szs);
                else v &= maskOf(szs);
                writeVal(dst, v, szd);
            } else {
                int sz = sizeOf(op[3]);
                Operand src = parseOperand(args[0]);
                Operand dst = parseOperand(args[1]);
                u64 v = readVal(src, sz);
                writeVal(dst, v, sz);
            }
            continue;
        }
        char suffix = op.back();
        int sz = sizeOf(suffix);
        string base = op.substr(0, op.size() - 1);
        if (base == "inc" || base == "dec" || base == "neg" || base == "not") {
            Operand a = parseOperand(args[0]);
            u64 v = readVal(a, sz);
            if (base == "inc") v++;
            else if (base == "dec") v--;
            else if (base == "neg") v = (u64)(-(long long)v);
            else v = ~v;
            writeVal(a, v, sz);
            continue;
        }
        Operand src = parseOperand(args[0]);
        Operand dst = parseOperand(args[1]);
        u64 a = readVal(src, sz);
        u64 b = readVal(dst, sz);
        u64 res = 0;
        if (base == "add") res = b + a;
        else if (base == "sub") res = b - a;
        else if (base == "imul") res = b * a;
        else if (base == "xor") res = b ^ a;
        else if (base == "or") res = b | a;
        else if (base == "and") res = b & a;
        else if (base == "sal" || base == "shl") res = b << a;
        else if (base == "sar") res = (u64)((long long)b >> a);
        else if (base == "shr") res = b >> a;
        writeVal(dst, res, sz);
    }
    for (int i = 0; i < 7; i++) {
        if (i) putchar(' ');
        printf("%llu", reg[i]);
    }
    putchar('\n');
    vector<u64> addrs;
    for (auto &kv : memStore) addrs.push_back(kv.first);
    sort(addrs.begin(), addrs.end());
    for (u64 a : addrs) printf("%llu %llu\n", a, memStore[a]);
    return 0;
}
// Time: O(n), Memory: O(n)
