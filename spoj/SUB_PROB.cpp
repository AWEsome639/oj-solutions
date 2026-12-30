#include <cstdio>
#include <cstring>
#include <string>
#include <iostream>
using namespace std;
static const int MAXS = 200005;
int ch[MAXS][62];
int link_[MAXS], len_[MAXS];
int sz, last;
inline int cid(char c){
    if (c>='A'&&c<='Z') return c-'A';
    if (c>='a'&&c<='z') return 26 + (c-'a');
    return 52 + (c-'0');
}
void init(){
    memset(ch[0], 0, sizeof(ch[0]));
    link_[0] = -1; len_[0] = 0; sz = 1; last = 0;
}
void extend(int c){
    int cur = sz++;
    memset(ch[cur], 0, sizeof(ch[cur]));
    len_[cur] = len_[last] + 1;
    int p = last;
    while (p != -1 && !ch[p][c]){ ch[p][c] = cur; p = link_[p]; }
    if (p == -1) link_[cur] = 0;
    else {
        int q = ch[p][c];
        if (len_[p] + 1 == len_[q]) link_[cur] = q;
        else {
            int clone = sz++;
            memcpy(ch[clone], ch[q], sizeof(ch[q]));
            len_[clone] = len_[p] + 1;
            link_[clone] = link_[q];
            while (p != -1 && ch[p][c] == q){ ch[p][c] = clone; p = link_[p]; }
            link_[q] = clone; link_[cur] = clone;
        }
    }
    last = cur;
}
int main(){
    string M;
    while (getline(cin, M)){
        if (!M.empty() && M.back()=='\r') M.pop_back();
        if (M.empty()) continue;
        init();
        for (size_t i=0;i<M.size();i++) extend(cid(M[i]));
        string nl;
        if (!getline(cin, nl)) break;
        if (!nl.empty() && nl.back()=='\r') nl.pop_back();
        int N = atoi(nl.c_str());
        for (int q=0;q<N;q++){
            string S;
            if (!getline(cin, S)) break;
            if (!S.empty() && S.back()=='\r') S.pop_back();
            int cur = 0; bool ok = true;
            for (size_t i=0;i<S.size();i++){
                int c = cid(S[i]);
                if (ch[cur][c]) cur = ch[cur][c];
                else { ok = false; break; }
            }
            printf("%c\n", ok?'Y':'N');
        }
    }
    return 0;
}
