#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W,M;
    if(scanf("%d %d %d",&H,&W,&M)!=3) return 0;
    vector<int> rh(M), rw(M);
    vector<int> row(H+1,0), col(W+1,0);
    for(int i=0;i<M;i++){
        scanf("%d %d",&rh[i],&rw[i]);
        row[rh[i]]++; col[rw[i]]++;
    }
    int maxRow=0,maxCol=0;
    for(int i=1;i<=H;i++) maxRow=max(maxRow,row[i]);
    for(int j=1;j<=W;j++) maxCol=max(maxCol,col[j]);
    long long numRow=0,numCol=0;
    for(int i=1;i<=H;i++) if(row[i]==maxRow) numRow++;
    for(int j=1;j<=W;j++) if(col[j]==maxCol) numCol++;
    long long pairs=numRow*numCol;
    long long blocked=0;
    for(int i=0;i<M;i++) if(row[rh[i]]==maxRow && col[rw[i]]==maxCol) blocked++;
    if(pairs-blocked>0) printf("%d\n",maxRow+maxCol);
    else printf("%d\n",maxRow+maxCol-1);
    return 0;
}
