// UOJ #98 【集训队互测2015】未来程序·改
// Model: tokenize -> recursive-descent parse per the statement's CFG -> tree-walk interpret.
// Semantics fixed by statement: uninitialised var = 0, function falling off end returns 0,
// all expressions fully evaluated (no short-circuit), logical results are 0/1,
// default int params by value, block scoping, arrays sized by decimal constants.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <vector>
#include <unordered_map>

typedef long long ll;

// ---------------- token ----------------
enum { T_NUM = 1, T_ID = 2, TO_SHL = 256, TO_SHR, TO_LE, TO_GE, TO_EQ, TO_NE, TO_AND, TO_OR };

struct Tok { int k; ll v; int nm; };

static std::vector<Tok> toks;
static size_t tp = 0;
static std::unordered_map<std::string, int> nameIds;
static std::vector<std::string> nameStrs;

static int intern(const std::string &s) {
    std::unordered_map<std::string, int>::iterator it = nameIds.find(s);
    if (it != nameIds.end()) return it->second;
    int id = (int)nameStrs.size();
    nameStrs.push_back(s);
    nameIds[s] = id;
    return id;
}

static void lex(const std::string &s) {
    size_t i = 0, n = s.size();
    while (i < n) {
        unsigned char c = (unsigned char)s[i];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') { i++; continue; }
        if (c >= '0' && c <= '9') {
            ll v = 0;
            while (i < n && s[i] >= '0' && s[i] <= '9') { v = v * 10 + (s[i] - '0'); i++; }
            Tok t; t.k = T_NUM; t.v = v; t.nm = -1; toks.push_back(t);
            continue;
        }
        if (isalpha(c) || c == '_') {
            size_t j = i;
            while (j < n && (isalnum((unsigned char)s[j]) || s[j] == '_')) j++;
            Tok t; t.k = T_ID; t.v = 0; t.nm = intern(s.substr(i, j - i));
            toks.push_back(t);
            i = j;
            continue;
        }
        if (i + 1 < n) {
            unsigned char d = (unsigned char)s[i + 1];
            int two = 0;
            if (c == '<' && d == '<') two = TO_SHL;
            else if (c == '>' && d == '>') two = TO_SHR;
            else if (c == '<' && d == '=') two = TO_LE;
            else if (c == '>' && d == '=') two = TO_GE;
            else if (c == '=' && d == '=') two = TO_EQ;
            else if (c == '!' && d == '=') two = TO_NE;
            else if (c == '&' && d == '&') two = TO_AND;
            else if (c == '|' && d == '|') two = TO_OR;
            if (two) {
                Tok t; t.k = two; t.v = 0; t.nm = -1; toks.push_back(t);
                i += 2;
                continue;
            }
        }
        Tok t; t.k = (int)c; t.v = 0; t.nm = -1; toks.push_back(t);
        i++;
    }
}

// ---------------- AST ----------------
enum { E_NUM = 1, E_VAR, E_ARR, E_CALL, E_BIN, E_UN, E_ASSIGN, E_CIN, E_COUT, E_ENDL };

struct Expr {
    int k, op, nm;
    ll num;
    std::vector<Expr *> ch;
};

enum { S_EXPR = 1, S_BLOCK, S_DECL, S_IF, S_WHILE, S_FOR, S_RET };

struct Decl { int nm; std::vector<int> dims; };

struct Stmt {
    int k;
    Expr *e;
    std::vector<Stmt *> sub;
    std::vector<Decl> decls;
    Stmt *a, *b, *c;
    Stmt() : k(0), e(0), a(0), b(0), c(0) {}
};

struct Func { int nm; std::vector<int> params; std::vector<Stmt *> body; };

static std::unordered_map<int, Func *> funcs;
static std::vector<Decl> globalDecls;

static void die(const char *why) {
    fprintf(stderr, "interpreter limit/unsupported: %s\n", why);
    fflush(stderr);
    abort();
}

// ---------------- parser ----------------
static int kd() { return tp < toks.size() ? toks[tp].k : -1; }
static bool isId(const char *s) {
    return tp < toks.size() && toks[tp].k == T_ID && nameStrs[toks[tp].nm] == s;
}
static void adv() { tp++; }
static void expect(int k) { if (kd() != k) die("expect token"); adv(); }

static Expr *mkExpr(int k) { Expr *e = new Expr(); e->k = k; e->op = 0; e->nm = -1; e->num = 0; return e; }
static Expr *mkBin(int op, Expr *l, Expr *r) {
    Expr *e = mkExpr(E_BIN); e->op = op; e->ch.push_back(l); e->ch.push_back(r); return e;
}

static Expr *parseExpr();

static Expr *parseAtom() {
    int k = kd();
    if (k == T_NUM) { Expr *e = mkExpr(E_NUM); e->num = toks[tp].v; adv(); return e; }
    if (k == '(') { adv(); Expr *e = parseExpr(); expect(')'); return e; }
    if (k == T_ID) {
        int id = toks[tp].nm;
        const std::string &s = nameStrs[id];
        if (s == "cin") { adv(); return mkExpr(E_CIN); }
        if (s == "cout") { adv(); return mkExpr(E_COUT); }
        if (s == "endl") { adv(); return mkExpr(E_ENDL); }
        adv();
        if (kd() == '(') {
            adv();
            Expr *e = mkExpr(E_CALL);
            e->nm = id;
            if (kd() != ')') {
                for (;;) {
                    e->ch.push_back(parseExpr());
                    if (kd() == ',') { adv(); continue; }
                    break;
                }
            }
            expect(')');
            return e;
        }
        if (kd() == '[') {
            Expr *e = mkExpr(E_ARR);
            e->nm = id;
            while (kd() == '[') { adv(); e->ch.push_back(parseExpr()); expect(']'); }
            return e;
        }
        Expr *e = mkExpr(E_VAR); e->nm = id; return e;
    }
    die("atom");
    return 0;
}

static bool lvlHas(int L, int k) {
    switch (L) {
        case 2: return k == '*' || k == '/' || k == '%';
        case 3: return k == '+' || k == '-';
        case 4: return k == '<' || k == TO_LE || k == '>' || k == TO_GE;
        case 5: return k == TO_EQ || k == TO_NE;
        case 6: return k == '^';
        case 7: return k == TO_AND;
        case 8: return k == TO_OR;
    }
    return false;
}

static Expr *parseLvl(int L) {
    if (L == 0) return parseAtom();
    if (L == 1) {
        int k = kd();
        if (k == '+' || k == '-' || k == '!') {
            adv();
            Expr *e = mkExpr(E_UN); e->op = k; e->ch.push_back(parseLvl(1)); return e;
        }
        return parseLvl(0);
    }
    Expr *l = parseLvl(L - 1);
    while (lvlHas(L, kd())) {
        int op = kd(); adv();
        l = mkBin(op, l, parseLvl(L - 1));
    }
    return l;
}

static Expr *parseUnit9() {
    Expr *l = parseLvl(8);
    if (kd() == '=') {
        adv();
        Expr *e = mkExpr(E_ASSIGN);
        e->ch.push_back(l);
        e->ch.push_back(parseUnit9());
        return e;
    }
    return l;
}

static Expr *parseExpr() {
    Expr *l = parseUnit9();
    while (kd() == TO_SHL || kd() == TO_SHR) {
        int op = kd(); adv();
        l = mkBin(op, l, parseUnit9());
    }
    return l;
}

static void parseRemainingDeclarators(const std::string &first, std::vector<Decl> &ds) {
    std::string nm = first;
    for (;;) {
        Decl d;
        d.nm = intern(nm);
        while (kd() == '[') {
            adv();
            if (kd() != T_NUM) die("array dim must be decimal constant");
            d.dims.push_back((int)toks[tp].v);
            adv();
            expect(']');
        }
        ds.push_back(d);
        if (kd() == ',') {
            adv();
            if (kd() != T_ID) die("declarator name");
            nm = nameStrs[toks[tp].nm];
            adv();
        } else break;
    }
}

static Stmt *parseStmt();

static Stmt *parseBlock() {
    expect('{');
    Stmt *s = new Stmt();
    s->k = S_BLOCK;
    while (kd() != '}' && kd() != -1) s->sub.push_back(parseStmt());
    expect('}');
    return s;
}

static Stmt *parseDeclStmt() {
    Stmt *s = new Stmt();
    s->k = S_DECL;
    if (kd() != T_ID) die("declarator name");
    std::string first = nameStrs[toks[tp].nm];
    adv();
    parseRemainingDeclarators(first, s->decls);
    return s;
}

static Stmt *parseStmt() {
    int k = kd();
    if (k == '{') return parseBlock();
    if (k == T_ID) {
        if (isId("int")) { adv(); Stmt *d = parseDeclStmt(); expect(';'); return d; }
        if (isId("if")) {
            adv();
            expect('(');
            Stmt *s = new Stmt(); s->k = S_IF;
            s->e = parseExpr();
            expect(')');
            s->a = parseStmt();
            if (isId("else")) { adv(); s->b = parseStmt(); }
            return s;
        }
        if (isId("while")) {
            adv();
            expect('(');
            Stmt *s = new Stmt(); s->k = S_WHILE;
            s->e = parseExpr();
            expect(')');
            s->a = parseStmt();
            return s;
        }
        if (isId("for")) {
            adv();
            expect('(');
            Stmt *s = new Stmt(); s->k = S_FOR;
            if (kd() != ';') {
                if (isId("int")) { adv(); s->a = parseDeclStmt(); }
                else { Stmt *t = new Stmt(); t->k = S_EXPR; t->e = parseExpr(); s->a = t; }
            }
            expect(';');
            if (kd() != ';') s->e = parseExpr();
            expect(';');
            if (kd() != ')') {
                if (isId("int")) { adv(); s->b = parseDeclStmt(); }
                else { Stmt *t = new Stmt(); t->k = S_EXPR; t->e = parseExpr(); s->b = t; }
            }
            expect(')');
            s->c = parseStmt();
            return s;
        }
        if (isId("return")) {
            adv();
            Stmt *s = new Stmt(); s->k = S_RET; s->e = parseExpr();
            expect(';');
            return s;
        }
    }
    Stmt *s = new Stmt();
    s->k = S_EXPR;
    s->e = parseExpr();
    expect(';');
    return s;
}

static void parseProgram() {
    while (tp < toks.size()) {
        if (!isId("int")) die("top level must be int");
        adv();
        if (kd() != T_ID) die("top level name");
        std::string nm = nameStrs[toks[tp].nm];
        adv();
        if (kd() == '(') {
            adv();
            Func *f = new Func();
            f->nm = intern(nm);
            if (kd() != ')') {
                if (!isId("int")) die("param type");
                adv();
                if (kd() != T_ID) die("param name");
                f->params.push_back(toks[tp].nm);
                adv();
                while (kd() == ',') {
                    adv();
                    if (!isId("int")) die("param type");
                    adv();
                    if (kd() != T_ID) die("param name");
                    f->params.push_back(toks[tp].nm);
                    adv();
                }
            }
            expect(')');
            Stmt *body = parseBlock();
            f->body = body->sub;
            funcs[f->nm] = f;
        } else {
            std::vector<Decl> ds;
            parseRemainingDeclarators(nm, ds);
            expect(';');
            for (size_t i = 0; i < ds.size(); i++) globalDecls.push_back(ds[i]);
        }
    }
}

// ---------------- runtime ----------------
struct GVar {
    std::vector<int> buf;
    int *p;
    std::vector<int> stride;
};

static std::vector<std::unordered_map<int, GVar *> > sc;
static std::vector<GVar *> arena;
static std::vector<size_t> mark;

static void pushScope() {
    sc.push_back(std::unordered_map<int, GVar *>());
    mark.push_back(arena.size());
}

static void popScope() {
    while (arena.size() > mark.back()) { delete arena.back(); arena.pop_back(); }
    mark.pop_back();
    sc.pop_back();
}

static GVar *declare(int nm, const std::vector<int> &dims) {
    GVar *v = new GVar();
    v->p = 0;
    if (dims.empty()) {
        v->buf.assign(1, 0);
        v->p = &v->buf[0];
    } else {
        ll tot = 1;
        for (size_t i = 0; i < dims.size(); i++) {
            if (dims[i] < 0) die("bad array size");
            tot *= (ll)dims[i];
            if (tot > (ll)(1 << 24)) die("array too large");
        }
        v->buf.assign((size_t)tot, 0);
        v->p = &v->buf[0];
        v->stride.resize(dims.size());
        ll s = 1;
        for (int i = (int)dims.size() - 1; i >= 0; i--) { v->stride[i] = (int)s; s *= (ll)dims[i]; }
    }
    // shadowing inside a scope is illegal C++; assignment is fine either way
    sc.back()[nm] = v;
    arena.push_back(v);
    return v;
}

static GVar *findVar(int nm) {
    for (size_t i = sc.size(); i-- > 0;) {
        std::unordered_map<int, GVar *>::iterator it = sc[i].find(nm);
        if (it != sc[i].end()) return it->second;
    }
    { fprintf(stderr, "unknown variable: %s\n", nameStrs[nm].c_str()); fflush(stderr); abort(); }
    return 0;
}

// output
static char obuf[1 << 16];
static size_t olen = 0;
static void flushOut() { if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; } }
static inline void oput(int c) {
    if (olen == sizeof(obuf)) flushOut();
    obuf[olen++] = (char)(unsigned char)c;
}
static inline void oputInt(int v) {
    unsigned u;
    if (v < 0) { oput('-'); u = 0u - (unsigned)v; } else u = (unsigned)v;
    char tmp[16];
    int n = 0;
    if (u == 0) tmp[n++] = '0';
    while (u) { tmp[n++] = (char)('0' + (u % 10)); u /= 10; }
    while (n) oput(tmp[--n]);
}

// program input (the N integers)
static std::vector<int> pin;
static size_t ppos = 0;

struct Val { int i; int k; }; // k: 0 int, 1 cin, 2 cout, 3 endl
static inline Val mkV(int i) { Val v; v.i = i; v.k = 0; return v; }

static bool retFlag = false;
static int retVal = 0;
static int callDepth = 0;
static int putcharId = -1;

// ---------------- iterative evaluator ----------------
// The first version ran the tree walk on a 256 MB pthread stack to survive deep
// interpreted recursion.  UOJ compiles without -pthread, so any pthread_*
// reference is an undefined symbol at link time (and a std::thread would need it
// too).  Below, the four mutually recursive routines (eval / lval / exec /
// callFunc) are fused into ONE explicit frame stack allocated on the heap:
// interpreted call depth is now bounded by memory, never by the C++ stack, and
// no thread is created.  Frame phases mirror the recursive version line by line;
// the mapping is documented in uoj-98b.md.
enum { F_EXPR = 1, F_LVAL, F_STMT, F_LIST, F_CALL };

struct Frame {
    int kind, ph;
    Expr *e;
    Stmt *s;
    const std::vector<Stmt *> *lst;
    Func *fn;
    size_t idx;
    Val v;
    int op;
    ll off;
    GVar *gv;
    size_t savSc, savAr;
    bool savRet;
    int savVal;
    std::vector<int> argv;
    Frame() : kind(0), ph(0), e(0), s(0), lst(0), fn(0), idx(0), op(0), off(0),
              gv(0), savSc(0), savAr(0), savRet(false), savVal(0) { v.i = 0; v.k = 0; }
};

static std::vector<Frame> fst;   // explicit interpreter stack (heap)
static Val GV;                   // value produced by the frame that just finished
static int *GP = 0;              // lvalue produced by the lval frame that just finished

static void pushE(Expr *e) { fst.emplace_back(); fst.back().kind = F_EXPR; fst.back().e = e; }
static void pushL(Expr *e) { fst.emplace_back(); fst.back().kind = F_LVAL; fst.back().e = e; }
static void pushS(Stmt *s) { fst.emplace_back(); fst.back().kind = F_STMT; fst.back().s = s; }
static void pushC(Expr *e) { fst.emplace_back(); fst.back().kind = F_CALL; fst.back().e = e; }
static void pushList(const std::vector<Stmt *> *l) { fst.emplace_back(); fst.back().kind = F_LIST; fst.back().lst = l; }

// Executes frames until the stack shrinks back to `base` (the caller's depth).
static void runMachine(size_t base) {
    while (fst.size() > base) {
        Frame &f = fst.back();

        // ---- statement list: `for (i=0; i<lst->size() && !retFlag; i++) exec(lst[i])`
        if (f.kind == F_LIST) {
            if (f.ph == 0) {
                if (f.idx < f.lst->size() && !retFlag) { f.ph = 1; pushS((*f.lst)[f.idx]); continue; }
                fst.pop_back();
                continue;
            }
            f.idx++; f.ph = 0;
            continue;
        }

        // ---- one statement
        if (f.kind == F_STMT) {
            Stmt *s = f.s;
            switch (s->k) {
            case S_EXPR:
                if (f.ph == 0) { f.ph = 1; pushE(s->e); continue; }
                fst.pop_back();
                continue;
            case S_BLOCK:
                if (f.ph == 0) { pushScope(); f.ph = 1; pushList(&s->sub); continue; }
                popScope(); fst.pop_back();
                continue;
            case S_DECL:
                for (size_t i = 0; i < s->decls.size(); i++) declare(s->decls[i].nm, s->decls[i].dims);
                fst.pop_back();
                continue;
            case S_IF:
                if (f.ph == 0) { f.ph = 1; pushE(s->e); continue; }
                if (f.ph == 1) {
                    if (GV.i != 0) { f.ph = 2; pushS(s->a); continue; }
                    if (s->b) { f.ph = 2; pushS(s->b); continue; }
                    fst.pop_back();
                    continue;
                }
                fst.pop_back();
                continue;
            case S_WHILE:
                if (f.ph == 0) { f.ph = 1; continue; }                 // loop head
                if (f.ph == 1) {
                    if (retFlag) { fst.pop_back(); continue; }
                    f.ph = 2; pushE(s->e); continue;
                }
                if (f.ph == 2) {
                    if (GV.i != 0) { f.ph = 3; pushS(s->a); continue; }
                    fst.pop_back();
                    continue;
                }
                f.ph = 1;                                              // body done
                continue;
            case S_FOR:
                // pushScope(); if (a) exec(a); while (!retFlag && (!e || cond)) {
                //   exec(c); if (retFlag) break; if (b) exec(b); } popScope();
                if (f.ph == 0) { pushScope(); f.ph = 1; continue; }
                if (f.ph == 1) { if (s->a) { f.ph = 2; pushS(s->a); continue; } f.ph = 3; continue; }
                if (f.ph == 2) { f.ph = 3; continue; }                 // init done
                if (f.ph == 3) {
                    if (retFlag) { popScope(); fst.pop_back(); continue; }
                    if (!s->e) { f.ph = 5; continue; }
                    f.ph = 4; pushE(s->e); continue;
                }
                if (f.ph == 4) {
                    if (GV.i == 0) { popScope(); fst.pop_back(); continue; }
                    f.ph = 5; continue;
                }
                if (f.ph == 5) { f.ph = 6; pushS(s->c); continue; }    // body
                if (f.ph == 6) {
                    if (retFlag) { popScope(); fst.pop_back(); continue; }
                    f.ph = 7; continue;
                }
                if (f.ph == 7) { if (s->b) { f.ph = 8; pushS(s->b); continue; } f.ph = 3; continue; }
                f.ph = 3;                                              // step done, next round
                continue;
            case S_RET:
                if (f.ph == 0) { f.ph = 1; pushE(s->e); continue; }
                retVal = GV.i; retFlag = true;
                fst.pop_back();
                continue;
            default:
                die("unknown stmt node");
            }
            continue;
        }

        // ---- expression
        if (f.kind == F_EXPR) {
            Expr *e = f.e;
            int ph = f.ph;
            if (ph == 0) {
                switch (e->k) {
                case E_NUM: GV = mkV((int)e->num); fst.pop_back(); continue;
                case E_VAR: GV = mkV(*findVar(e->nm)->p); fst.pop_back(); continue;
                case E_CIN: { Val v; v.i = 0; v.k = 1; GV = v; fst.pop_back(); continue; }
                case E_COUT: { Val v; v.i = 0; v.k = 2; GV = v; fst.pop_back(); continue; }
                case E_ENDL: { Val v; v.i = 0; v.k = 3; GV = v; fst.pop_back(); continue; }
                case E_ARR: f.ph = 1; pushL(e); continue;
                case E_CALL: f.ph = 1; pushC(e); continue;
                case E_UN: f.ph = 1; pushE(e->ch[0]); continue;
                case E_ASSIGN: f.ph = 1; pushE(e->ch[1]); continue;    // RHS first, then lvalue
                case E_BIN: f.op = e->op; f.ph = 1; pushE(e->ch[0]); continue;
                default: die("unknown expr node");
                }
                continue;
            }
            switch (e->k) {
            case E_ARR:
                GV = mkV(*GP);
                fst.pop_back();
                continue;
            case E_CALL:
                fst.pop_back();                                        // GV already the return value
                continue;
            case E_UN: {
                Val a = GV;
                if (a.k != 0) die("unary on stream");
                int r;
                if (e->op == '-') r = (int)(0ll - (ll)a.i);
                else if (e->op == '+') r = a.i;
                else r = (a.i == 0);
                GV = mkV(r);
                fst.pop_back();
                continue;
            }
            case E_ASSIGN:
                if (ph == 1) {
                    f.v = GV;
                    if (f.v.k != 0) die("assign stream");
                    f.ph = 2; pushL(e->ch[0]); continue;
                }
                *GP = f.v.i; GV = f.v;
                fst.pop_back();
                continue;
            case E_BIN:
                if (f.op == TO_SHL || f.op == TO_SHR) {                // streamOp
                    if (ph == 1) {
                        Val L = GV;
                        if (f.op == TO_SHR) {
                            if (L.k != 1) die(">> needs cin on the left");
                            f.ph = 2; pushL(e->ch[1]); continue;
                        }
                        if (L.k != 2) die("<< needs cout on the left");
                        {
                            Expr *r = e->ch[1];
                            if (r->k == E_ENDL) { oput('\n'); Val v; v.i = 0; v.k = 2; GV = v; fst.pop_back(); continue; }
                            f.ph = 2; pushE(r); continue;
                        }
                    }
                    if (f.op == TO_SHR) {
                        if (ppos >= pin.size()) die("cin out of input ints");
                        *GP = pin[ppos++];
                        Val v; v.i = 0; v.k = 1; GV = v;
                        fst.pop_back();
                        continue;
                    }
                    {
                        Val R = GV;
                        if (R.k == 3) { oput('\n'); Val v; v.i = 0; v.k = 2; GV = v; }
                        else {
                            if (R.k != 0) die("cout << stream");
                            oputInt(R.i);
                            Val v; v.i = 0; v.k = 2; GV = v;
                        }
                    }
                    fst.pop_back();
                    continue;
                }
                if (ph == 1) { f.v = GV; f.ph = 2; pushE(e->ch[1]); continue; }
                {
                    Val A = f.v, B = GV;
                    if (A.k != 0 || B.k != 0) die("arith on stream");
                    int a = A.i, b = B.i, r;
                    switch (f.op) {
                        case '*': r = (int)((ll)a * (ll)b); break;
                        case '/': if (b == 0) die("div by zero"); r = (int)((ll)a / (ll)b); break;
                        case '%': if (b == 0) die("mod by zero"); r = (int)((ll)a % (ll)b); break;
                        case '+': r = (int)((ll)a + (ll)b); break;
                        case '-': r = (int)((ll)a - (ll)b); break;
                        case '<': r = (a < b); break;
                        case TO_LE: r = (a <= b); break;
                        case '>': r = (a > b); break;
                        case TO_GE: r = (a >= b); break;
                        case TO_EQ: r = (a == b); break;
                        case TO_NE: r = (a != b); break;
                        case '^': r = ((a == 0) != (b == 0)); break;
                        case TO_AND: r = (a != 0 && b != 0); break;
                        case TO_OR: r = (a != 0 || b != 0); break;
                        default: die("unknown binary operator"); r = 0;
                    }
                    GV = mkV(r);
                }
                fst.pop_back();
                continue;
            default:
                die("unknown expr node");
            }
            continue;
        }

        // ---- lvalue: exactly one pointer (E_VAR or E_ARR) is produced
        if (f.kind == F_LVAL) {
            Expr *e = f.e;
            if (f.ph == 0) {
                if (e->k == E_VAR) { GP = findVar(e->nm)->p; fst.pop_back(); continue; }
                if (e->k != E_ARR) die("not an lvalue");
                f.gv = findVar(e->nm);
                if (e->ch.size() != f.gv->stride.size()) die("subscript count mismatch");
                f.off = 0; f.idx = 0; f.ph = 1;
                continue;
            }
            if (f.ph == 1) {
                if (f.idx < e->ch.size()) { f.ph = 2; pushE(e->ch[f.idx]); continue; }
                if (f.off < 0 || f.off >= (ll)f.gv->buf.size()) {
                    fprintf(stderr, "array %s index %lld out of [0,%zu)\n",
                            nameStrs[e->nm].c_str(), f.off, f.gv->buf.size());
                    fflush(stderr);
                    abort();
                }
                GP = f.gv->p + f.off;
                fst.pop_back();
                continue;
            }
            if (GV.k != 0) die("array index is not int");
            f.off += (ll)GV.i * (ll)f.gv->stride[f.idx];
            f.idx++; f.ph = 1;
            continue;
        }

        // ---- function call (putchar is a builtin, resolved before user funcs)
        if (f.kind == F_CALL) {
            Expr *e = f.e;
            if (f.ph == 0) {
                if (e->nm == putcharId) {
                    if (e->ch.size() != 1) die("putchar arity");
                    f.ph = 2; pushE(e->ch[0]); continue;
                }
                std::unordered_map<int, Func *>::iterator it = funcs.find(e->nm);
                if (it == funcs.end()) die("unknown function");
                f.fn = it->second;
                size_t n = e->ch.size();
                if (n != f.fn->params.size()) die("arg count mismatch");
                f.argv.assign(n, 0);
                f.idx = 0;
                if (n == 0) { f.ph = 3; continue; }
                f.ph = 1; pushE(e->ch[0]); continue;                   // args evaluated in caller scope
            }
            if (f.ph == 1) {
                if (GV.k != 0) die("stream as argument");
                f.argv[f.idx] = GV.i;
                f.idx++;
                if (f.idx < e->ch.size()) { pushE(e->ch[f.idx]); continue; }
                f.ph = 3;
                continue;
            }
            if (f.ph == 2) {                                            // putchar argument
                Val v = GV;
                if (v.k != 0) die("putchar arg");
                oput(v.i & 0xff);
                GV = mkV(v.i);
                fst.pop_back();
                continue;
            }
            if (f.ph == 3) {                                            // enter the callee
                if (++callDepth > 200000) die("call depth");
                f.savSc = sc.size(); f.savAr = arena.size();
                pushScope();
                for (size_t i = 0; i < e->ch.size(); i++) {
                    GVar *g = declare(f.fn->params[i], std::vector<int>());
                    g->p[0] = f.argv[i];
                }
                f.savRet = retFlag;
                f.savVal = retVal;
                retFlag = false;
                retVal = 0;
                f.ph = 4; pushList(&f.fn->body); continue;
            }
            // ph == 4: body ran to the end or hit a return
            int r = retFlag ? retVal : 0;   // falling off the end returns 0
            retFlag = f.savRet;
            retVal = f.savVal;
            while (sc.size() > f.savSc) popScope();
            while (arena.size() > f.savAr) { delete arena.back(); arena.pop_back(); }
            callDepth--;
            GV = mkV(r);
            fst.pop_back();
            continue;
        }

        die("bad frame kind");
    }
}

static void execList(const std::vector<Stmt *> *lst) {
    size_t base = fst.size();
    pushList(lst);
    runMachine(base);
}

// ---------------- driver ----------------
static std::string g_in;

static void solve() {
    // 1. read all of stdin
    std::string &b = g_in;
    char tmp[1 << 16];
    size_t got;
    while ((got = fread(tmp, 1, sizeof(tmp), stdin)) > 0) b.append(tmp, got);

    size_t p = 0, len = b.size();
    // 2. first token: N
    while (p < len && !(isdigit((unsigned char)b[p]) || b[p] == '-')) p++;
    bool neg = false;
    if (p < len && b[p] == '-') { neg = true; p++; }
    ll N = 0;
    while (p < len && isdigit((unsigned char)b[p])) { N = N * 10 + (b[p] - '0'); p++; }
    if (neg) N = -N;
    if (N < 0 || N > 100000000) die("bad N");
    pin.reserve((size_t)N);
    for (ll i = 0; i < N; i++) {
        while (p < len && !(isdigit((unsigned char)b[p]) || b[p] == '-')) p++;
        if (p >= len) die("not enough input ints");
        bool ng = false;
        if (b[p] == '-') { ng = true; p++; }
        ll v = 0;
        while (p < len && isdigit((unsigned char)b[p])) { v = v * 10 + (b[p] - '0'); p++; }
        pin.push_back(ng ? (int)0 - (int)v : (int)v);
    }
    // 3. rest of the current line is separator; the source follows
    while (p < len && b[p] != '\n') p++;
    if (p < len) p++;
    std::string src = b.substr(p);
    b.clear(); b.shrink_to_fit();

    // 4. drop the fixed three-line prologue
    size_t q = src.find("using namespace std;");
    if (q != std::string::npos) src.erase(0, q + 20);

    putcharId = intern(std::string("putchar"));
    lex(src);
    src.clear(); src.shrink_to_fit();
    parseProgram();

    // 5. run
    sc.reserve(64);
    mark.reserve(64);
    pushScope();
    for (size_t i = 0; i < globalDecls.size(); i++) declare(globalDecls[i].nm, globalDecls[i].dims);
    Func *mf = 0;
    {
        std::unordered_map<int, Func *>::iterator it = funcs.find(intern(std::string("main")));
        if (it != funcs.end()) mf = it->second;
    }
    if (!mf) die("no main");
    callDepth = 0;
    pushScope();
    fst.reserve(1024);
    execList(&mf->body);
    flushOut();
}

int main() {
    solve();
    fflush(stdout);
    return 0;
}
