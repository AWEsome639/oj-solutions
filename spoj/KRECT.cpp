#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int main(){
    int M,N,K;
    if(scanf("%d %d %d",&M,&N,&K)!=3) return 0;
    static char board[105][105];
    for(int i=0;i<M;i++) scanf("%s", board[i]);
    long long ans=0;
    for(int top=0;top<M;top++){
        static int colMask[105];
        for(int j=0;j<N;j++) colMask[j]=0;
        for(int bot=top;bot<M;bot++){
            for(int j=0;j<N;j++) colMask[j] |= 1<<(board[bot][j]-'A');
            int c1[26]={0}, c2[26]={0};
            int d1=0, d2=0, L=0, L2=0;
            for(int r=0;r<N;r++){
                int m=colMask[r];
                for(int b=0;b<26;b++) if(m>>b&1){ if(c1[b]++==0) d1++; if(c2[b]++==0) d2++; }
                while(d1>K){
                    int mm=colMask[L];
                    for(int b=0;b<26;b++) if(mm>>b&1){ if(--c1[b]==0) d1--; }
                    L++;
                }
                while(L2<=r && d2>K-1){
                    int mm=colMask[L2];
                    for(int b=0;b<26;b++) if(mm>>b&1){ if(--c2[b]==0) d2--; }
                    L2++;
                }
                if(d1==K) ans += (long long)(L2-L);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
