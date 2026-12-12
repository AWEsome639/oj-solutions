#include <bits/stdc++.h>
using namespace std;
const int MOD=1000000007;
int n;
bool grid[155][155];
long long dpPrev[2][2][155][155];
long long sums1[2][2][155][155];
long long sums2[2][2][155][155];
long long dpNext[2][2][155][155];

int main(){
    scanf("%d",&n);
    for(int y=0;y<n;y++){
        static char row[155];
        scanf("%s",row);
        for(int x=0;x<n;x++) grid[y][x]=row[x]=='G';
    }
    long long answer=0;
    for(int y=0;y<n;y++){
        memset(sums1,0,sizeof(sums1));
        for(int x2=0;x2<n;x2++)
          for(int x1=x2;x1>=0;x1--)
            for(int b=0;b<2;b++){
                sums1[0][b][x1][x2]=dpPrev[0][b][x1][x2];
                if(x1<x2) sums1[0][b][x1][x2]=(sums1[0][b][x1][x2]+sums1[0][b][x1+1][x2])%MOD;
            }
        for(int x2=0;x2<n;x2++)
          for(int x1=0;x1<=x2;x1++)
            for(int b=0;b<2;b++){
                sums1[1][b][x1][x2]=dpPrev[1][b][x1][x2];
                if(x1>0) sums1[1][b][x1][x2]=(sums1[1][b][x1][x2]+sums1[1][b][x1-1][x2]+dpPrev[0][b][x1-1][x2])%MOD;
            }
        memset(sums2,0,sizeof(sums2));
        for(int x1=0;x1<n;x1++)
          for(int x2=x1;x2<n;x2++)
            for(int a=0;a<2;a++){
                sums2[a][0][x1][x2]=sums1[a][0][x1][x2];
                if(x2>x1) sums2[a][0][x1][x2]=(sums2[a][0][x1][x2]+sums2[a][0][x1][x2-1])%MOD;
            }
        for(int x1=0;x1<n;x1++)
          for(int x2=n-1;x2>=x1;x2--)
            for(int a=0;a<2;a++){
                sums2[a][1][x1][x2]=sums1[a][1][x1][x2];
                if(x2<n-1) sums2[a][1][x1][x2]=(sums2[a][1][x1][x2]+sums2[a][1][x1][x2+1]+sums1[a][0][x1][x2+1])%MOD;
            }
        memset(dpNext,0,sizeof(dpNext));
        for(int x1=0;x1<n;x1++){
            bool valid=true;
            for(int x2=x1;x2<n;x2++){
                valid=valid&&grid[y][x2];
                if(valid){
                    dpNext[0][0][x1][x2]=(sums2[0][0][x1][x2]+1)%MOD;
                    long long sub=0;
                    if(x2<n-1) sub=(sums2[0][1][x2+1][x2+1]+dpPrev[0][0][x2+1][x2+1])%MOD;
                    dpNext[0][1][x1][x2]=(sums2[0][1][x1][x2]-sub+2LL*MOD)%MOD;
                    dpNext[1][0][x1][x2]=sums2[1][0][x1][x2];
                    dpNext[1][1][x1][x2]=sums2[1][1][x1][x2];
                }
            }
        }
        memcpy(dpPrev,dpNext,sizeof(dpPrev));
        for(int a=0;a<2;a++) for(int b=0;b<2;b++)
          for(int l=0;l<n;l++) for(int r=l;r<n;r++)
            answer=(answer+dpPrev[a][b][l][r])%MOD;
    }
    printf("%lld\n",answer);
    return 0;
}
// Time: O(N^3), Memory: O(N^2)
