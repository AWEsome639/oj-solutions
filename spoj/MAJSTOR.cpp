#include <bits/stdc++.h>
using namespace std;
static int sc(char a,char b){
    if(a==b) return 1;
    if((a=='S'&&b=='P')||(a=='P'&&b=='R')||(a=='R'&&b=='S')) return 2;
    return 0;
}
int main(){
    int R,N;
    char sven[64], f[55][64];
    if(scanf("%d",&R)!=1) return 0;
    scanf("%s",sven);
    scanf("%d",&N);
    for(int i=0;i<N;i++) scanf("%s",f[i]);
    int actual=0, best=0;
    char syms[3]={'S','P','R'};
    for(int r=0;r<R;r++){
        for(int i=0;i<N;i++) actual+=sc(sven[r],f[i][r]);
        int mx=0;
        for(int k=0;k<3;k++){
            int cur=0;
            for(int i=0;i<N;i++) cur+=sc(syms[k],f[i][r]);
            if(cur>mx) mx=cur;
        }
        best+=mx;
    }
    printf("%d\n%d\n",actual,best);
    return 0;
}
