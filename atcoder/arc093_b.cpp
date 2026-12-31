#include <bits/stdc++.h>
using namespace std;
int A,B;
char g[105][105];
int main(){
    scanf("%d %d",&A,&B);
    int H=100,W=100;
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) g[i][j]= (i<50?'#':'.');
    int needW=A-1, needB=B-1;
    int placed=0;
    for(int i=1;i<50&&placed<needW;i+=2) for(int j=1;j<W&&placed<needW;j+=2){ g[i][j]='.'; placed++; }
    placed=0;
    for(int i=51;i<H&&placed<needB;i+=2) for(int j=1;j<W&&placed<needB;j+=2){ g[i][j]='#'; placed++; }
    printf("%d %d\n",H,W);
    for(int i=0;i<H;i++){ g[i][W]=0; printf("%s\n",g[i]); }
    return 0;
}
