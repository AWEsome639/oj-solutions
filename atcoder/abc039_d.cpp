#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W;
    if(scanf("%d %d",&H,&W)!=2) return 0;
    vector<string> S(H);
    for(int i=0;i<H;i++){ char t[105]; scanf("%s",t); S[i]=string(t); }
    vector<string> A(H,string(W,'.'));
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        bool all=true;
        for(int di=-1;di<=1 && all;di++) for(int dj=-1;dj<=1;dj++){
            int ni=i+di, nj=j+dj;
            if(ni<0||ni>=H||nj<0||nj>=W) continue;
            if(S[ni][nj]!='#'){ all=false; break; }
        }
        if(all && S[i][j]=='#') A[i][j]='#';
    }
    vector<string> B(H,string(W,'.'));
    for(int i=0;i<H;i++) for(int j=0;j<W;j++){
        if(A[i][j]!='#') continue;
        for(int di=-1;di<=1;di++) for(int dj=-1;dj<=1;dj++){
            int ni=i+di,nj=j+dj;
            if(ni<0||ni>=H||nj<0||nj>=W) continue;
            B[ni][nj]='#';
        }
    }
    if(B!=S){ puts("impossible"); return 0; }
    puts("possible");
    for(int i=0;i<H;i++) printf("%s\n",A[i].c_str());
    return 0;
}
