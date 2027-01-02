#include <bits/stdc++.h>
using namespace std;
// 单轴：Aoki 可保活的位置集合恒为区间 [lo,hi]
// 返回 true = 该轴 Tak 能强制出界
static bool takWin1(long long L, long long start, const string& S, const string& T, char cpos, char cneg){
    long long lo=1, hi=L;              // 走完 N 步之后：在格内即活
    for(int i=(int)S.size()-1;i>=0;i--){
        int s = (S[i]==cpos) ? +1 : (S[i]==cneg ? -1 : 0);
        int a = (T[i]==cpos) ? +1 : (T[i]==cneg ? -1 : 0);
        long long okl = min(lo, lo-a), okh = max(hi, hi-a);   // Aoki 出手后可达且安全
        long long ql = max(1LL, okl), qh = min(L, okh);       // 落点必须仍在格内
        if(ql>qh) return true;                                 // 没有任何安全落点
        long long nl=1, nh=L;
        // Tak 不动：p ∈ [ql,qh]
        nl=max(nl, ql); nh=min(nh, qh);
        // Tak 沿 s 走：p+s ∈ [ql,qh] 且 p ∈ [1,L]
        nl=max(nl, ql-s); nh=min(nh, qh-s);
        lo=nl; hi=nh;
        if(lo>hi) return true;
    }
    return !(start>=lo && start<=hi);
}
int main(){
    long long H,W,N;
    if(scanf("%lld %lld %lld",&H,&W,&N)!=3) return 0;
    long long sr,sc; scanf("%lld %lld",&sr,&sc);
    char bs[200005], bt[200005];
    if(scanf("%s",bs)!=1) return 0;
    if(scanf("%s",bt)!=1) return 0;
    string S(bs), T(bt);
    bool winR = takWin1(H, sr, S, T, 'D', 'U');
    bool winC = takWin1(W, sc, S, T, 'R', 'L');
    puts((winR||winC) ? "NO" : "YES");   // YES = 棋子留在格内
    return 0;
}
