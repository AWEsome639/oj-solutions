#include <bits/stdc++.h>
using namespace std;
int B[3][3], C[3][3];
unordered_map<int,int> memo;
int W;
int evalBoard(int st){
    // st: base4, 1 = O, 2 = X
    int diff=0;
    for(int i=0;i<2;i++) for(int j=0;j<3;j++){
        int a=(st>>(2*(i*3+j)))&3, b=(st>>(2*((i+1)*3+j)))&3;
        diff += (a==b)? B[i][j] : -B[i][j];
    }
    for(int i=0;i<3;i++) for(int j=0;j<2;j++){
        int a=(st>>(2*(i*3+j)))&3, b=(st>>(2*(i*3+j+1)))&3;
        diff += (a==b)? C[i][j] : -C[i][j];
    }
    return diff;
}
int filled(int st){ int c=0; for(int k=0;k<9;k++) if(((st>>(2*k))&3)!=0) c++; return c; }
int solve(int st){
    int f=filled(st);
    if(f==9) return evalBoard(st);
    auto it=memo.find(st);
    if(it!=memo.end()) return it->second;
    bool oTurn = (f%2==0);
    int best = oTurn ? INT_MIN : INT_MAX;
    for(int k=0;k<9;k++){
        if(((st>>(2*k))&3)!=0) continue;
        int ns = st | ((oTurn?1:2)<<(2*k));
        int v = solve(ns);
        if(oTurn){ if(v>best) best=v; } else { if(v<best) best=v; }
    }
    memo[st]=best;
    return best;
}
int main(){
    for(int i=0;i<2;i++) for(int j=0;j<3;j++) scanf("%d",&B[i][j]);
    for(int i=0;i<3;i++) for(int j=0;j<2;j++) scanf("%d",&C[i][j]);
    W=0;
    for(int i=0;i<2;i++) for(int j=0;j<3;j++) W+=B[i][j];
    for(int i=0;i<3;i++) for(int j=0;j<2;j++) W+=C[i][j];
    int best=solve(0);
    int so=(W+best)/2, sx=(W-best)/2;
    printf("%d\n%d\n", so, sx);
    return 0;
}
