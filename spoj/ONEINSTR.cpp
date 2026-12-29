#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Instr { ll A, B; int C; };
static const int CNEXT = -1;
static const int CEND = -2;
static const ll TOK_BASE = 1000000;

static vector<Instr> code;
static vector<int> labelPos;

static int newLabel() {
    int id = (int)labelPos.size();
    labelPos.push_back(-1);
    return -(100000 + id);
}
static void bindLabel(int lbl) {
    int id = -lbl - 100000;
    labelPos[id] = (int)code.size();
}
static void emit(ll A, ll B, int C = CNEXT) {
    code.push_back({A, B, C});
}
static int CELL_CNT = 0;
static inline ll allocCell() { return TOK_BASE + (CELL_CNT++); }

static ll Z, ONE, NEGONE, T1, DL, DR, DQ, SL, SR;
static ll ML, MR, MQ;
static int DIV_LABEL = 0, MUL_LABEL = 0;
static vector<int> callZeroIdx, callAddIdx, callMulZeroIdx, callMulAddIdx;

static void zeroCell(ll x) { emit(x, x, CNEXT); }
static void setConst(ll cell, ll c) {
    zeroCell(cell);
    if (c > 0) emit(-c, cell, CNEXT);
}
static void addTo(ll dst, ll src) {
    zeroCell(Z);
    emit(src, Z, CNEXT);
    emit(Z, dst, CNEXT);
}
static void copyCell(ll dst, ll src) {
    zeroCell(dst);
    addTo(dst, src);
}
static void negateCell(ll x) {
    zeroCell(T1);
    emit(x, T1, CNEXT);      // T1 = -x
    zeroCell(x);
    zeroCell(Z);
    emit(T1, Z, CNEXT);      // Z = -T1 = x
    emit(Z, x, CNEXT);       // x = -Z = -x_old
}
static void absWithFlag(ll x, ll flag) {
    zeroCell(flag);
    zeroCell(T1);
    emit(x, T1, CNEXT);      // T1 = -x
    zeroCell(Z);
    int lNonNeg = newLabel();
    emit(Z, T1, lNonNeg);    // if -x <= 0 (x>=0) skip; else x<0
    zeroCell(x);
    emit(T1, Z, CNEXT);      // Z = -T1 = x (negative)
    emit(Z, x, CNEXT);       // x = -x_old
    emit(NEGONE, flag, CNEXT); // flag = 1
    bindLabel(lNonNeg);
}
static void emitMulCall(ll L, ll R) {
    copyCell(ML, L);
    copyCell(MR, R);
    int s = (int)code.size();
    emit(0, 0, CNEXT);
    ll retAddr = 9 + 3LL * (s + 3);
    emit(-retAddr, 0, CNEXT);
    emit(Z, Z, MUL_LABEL);
    callMulZeroIdx.push_back(s);
    callMulAddIdx.push_back(s + 1);
    copyCell(L, MQ);
}
static void emitMulRoutine(int &retInstrIdx) {
    bindLabel(MUL_LABEL);
    zeroCell(MQ);
    absWithFlag(ML, SL);
    absWithFlag(MR, SR);
    // compare ML - MR
    zeroCell(T1);
    addTo(T1, ML);
    emit(MR, T1, CNEXT); // T1 = ML - MR
    zeroCell(Z);
    int lNoSwap = newLabel();
    emit(Z, T1, lNoSwap); // if ML<=MR jump noSwap; else swap ML,MR
    copyCell(T1, ML);
    copyCell(ML, MR);
    copyCell(MR, T1);
    bindLabel(lNoSwap);
    // now ML<=MR: counter=ML, addend=MR; if ML==0 done
    int lLoop = newLabel(), lDone = newLabel();
    zeroCell(Z);
    emit(Z, ML, lDone);
    bindLabel(lLoop);
    addTo(MQ, MR);
    emit(ONE, ML, lDone);
    emit(Z, Z, lLoop);
    bindLabel(lDone);
    int lSkipL = newLabel(), lSkipR = newLabel();
    zeroCell(Z);
    emit(Z, SL, lSkipL);
    negateCell(MQ);
    bindLabel(lSkipL);
    zeroCell(Z);
    emit(Z, SR, lSkipR);
    negateCell(MQ);
    bindLabel(lSkipR);
    retInstrIdx = (int)code.size();
    emit(Z, Z, CEND);
}
static void emitDivCall(ll L, ll R) {
    copyCell(DL, L);
    copyCell(DR, R);
    int s = (int)code.size();
    // zero return C-word
    emit(0, 0, CNEXT);
    ll retAddr = 9 + 3LL * (s + 3);
    // add retAddr to return C-word
    emit(-retAddr, 0, CNEXT);
    // jump to routine
    emit(Z, Z, DIV_LABEL);
    callZeroIdx.push_back(s);
    callAddIdx.push_back(s + 1);
    copyCell(L, DQ);
}
static void emitDivRoutine(int &retInstrIdx) {
    bindLabel(DIV_LABEL);
    zeroCell(DQ);
    absWithFlag(DL, SL);
    absWithFlag(DR, SR);
    zeroCell(Z);
    int lDone = newLabel(), lLoop = newLabel(), lNonPos = newLabel(), lInc = newLabel();
    int lSkipL = newLabel(), lSkipR = newLabel();
    emit(Z, DL, lDone); // if DL<=0 (zero) jump done
    bindLabel(lLoop);
    emit(DR, DL, lNonPos); // DL -= DR; if >0 fallthrough, else jump nonpos
    emit(NEGONE, DQ, CNEXT); // DQ++
    emit(Z, Z, lLoop);
    bindLabel(lNonPos);
    zeroCell(T1);
    emit(DL, T1, CNEXT); // T1=-DL >=0
    zeroCell(Z);
    emit(Z, T1, lInc); // if T1<=0 (DL==0) jump inc; else DL<0 fallthrough
    emit(Z, Z, lDone);
    bindLabel(lInc);
    emit(NEGONE, DQ, CNEXT);
    bindLabel(lDone);
    // apply signs: negate DQ if SL==1; negate DQ if SR==1
    zeroCell(Z);
    emit(Z, SL, lSkipL);
    negateCell(DQ);
    bindLabel(lSkipL);
    zeroCell(Z);
    emit(Z, SR, lSkipR);
    negateCell(DQ);
    bindLabel(lSkipR);
    retInstrIdx = (int)code.size();
    emit(Z, Z, CEND); // C-word will be overwritten at each call
}
static void resolveCode(int &m, int &dataBase, int divRetIdx, int mulRetIdx) {
    m = (int)code.size();
    dataBase = 9 + 3 * m;
    int divRetWordAddr = 9 + 3 * divRetIdx + 2;
    int mulRetWordAddr = 9 + 3 * mulRetIdx + 2;
    for (int idx : callZeroIdx) { code[idx].A = divRetWordAddr; code[idx].B = divRetWordAddr; }
    for (int idx : callAddIdx) { code[idx].B = divRetWordAddr; }
    for (int idx : callMulZeroIdx) { code[idx].A = mulRetWordAddr; code[idx].B = mulRetWordAddr; }
    for (int idx : callMulAddIdx) { code[idx].B = mulRetWordAddr; }
    for (int i = 0; i < m; i++) {
        auto isTemp = [&](ll x){ return x >= TOK_BASE; };
        auto resolveMem = [&](ll x)->ll {
            if (isTemp(x)) return dataBase + (int)(x - TOK_BASE);
            return x;
        };
        if (isTemp(code[i].A)) code[i].A = resolveMem(code[i].A);
        // negative A stays immediate
        if (isTemp(code[i].B)) code[i].B = resolveMem(code[i].B);
        int c = code[i].C;
        if (c == CNEXT) code[i].C = 9 + 3 * (i + 1);
        else if (c == CEND) code[i].C = 10000;
        else {
            int id = -c - 100000;
            code[i].C = 9 + 3 * labelPos[id];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    bool first = true;
    while (getline(cin, line)) {
        // skip whitespace-only lines
        bool any=false; for(char c:line) if(!isspace((unsigned char)c)){any=true;break;}
        if(!any) continue;
        code.clear(); labelPos.clear(); callZeroIdx.clear(); callAddIdx.clear(); callMulZeroIdx.clear(); callMulAddIdx.clear();
        DIV_LABEL = newLabel(); MUL_LABEL = newLabel();
        // allocate scratch tokens same order
        // Reassign tokens to indices 0..8
        Z=TOK_BASE+0; ONE=TOK_BASE+1; NEGONE=TOK_BASE+2; T1=TOK_BASE+3;
        DL=TOK_BASE+4; DR=TOK_BASE+5; DQ=TOK_BASE+6; SL=TOK_BASE+7; SR=TOK_BASE+8;
        ML=TOK_BASE+9; MR=TOK_BASE+10; MQ=TOK_BASE+11;
        CELL_CNT=12;
        // initialize ONE=1, NEGONE=-1
        setConst(ONE, 1);
        zeroCell(NEGONE);
        emit(ONE, NEGONE, CNEXT);
        vector<ll> st;
        stringstream ss(line);
        string tok; bool bad=false;
        while (ss >> tok) {
            if (tok=="+" || tok=="-" || tok=="*" || tok=="/") {
                if (st.size()<2) { bad=true; break; }
                ll R=st.back(); st.pop_back();
                ll L=st.back(); st.pop_back();
                if (tok=="+") {
                    addTo(L, R);
                    st.push_back(L);
                } else if (tok=="-") {
                    emit(R, L, CNEXT);
                    st.push_back(L);
                } else if (tok=="*") {
                    emitMulCall(L,R);
                    st.push_back(L);
                } else {
                    emitDivCall(L,R);
                    st.push_back(L);
                }
            } else if (tok.size()>=2 && tok[0]=='M' && isdigit((unsigned char)tok[1])) {
                int v=0; for(size_t i=1;i<tok.size();i++) if(isdigit((unsigned char)tok[i])) v=v*10+(tok[i]-'0');
                ll cell=allocCell();
                copyCell(cell, v); // v is small variable index
                st.push_back(cell);
            } else {
                long long c=0; for(char ch:tok) if(isdigit((unsigned char)ch)) c=c*10+(ch-'0');
                ll cell=allocCell();
                setConst(cell, c);
                st.push_back(cell);
            }
        }
        if (bad || st.empty()) continue;
        ll resultCell=st.back();
        copyCell(0, resultCell);
        emit(Z, Z, CEND);
        int divRetIdx=-1, mulRetIdx=-1;
        emitDivRoutine(divRetIdx);
        emitMulRoutine(mulRetIdx);
        int m, dataBase;
        resolveCode(m, dataBase, divRetIdx, mulRetIdx);
        if (!first) cout << '\n';
        first = false;
        cout << m << '\n';
        for (int i=0;i<m;i++) {
            cout << code[i].A << ' ' << code[i].B << ' ' << code[i].C << '\n';
        }
    }
    return 0;
}
