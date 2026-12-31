#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
static char rbuf[1<<16]; static int rpos=0, rlen=0;
static inline int gc(){
    if(rpos>=rlen){ rlen=(int)fread(rbuf,1,sizeof(rbuf),stdin); rpos=0; if(rlen<=0) return -1; }
    return (unsigned char)rbuf[rpos++];
}
static inline int ri(){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9')) c=gc();
    if(c==-1) return -1;
    int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
    return x;
}
static int q[128];
static int dp[128][128];
int main(){
    int T=ri();
    if(T<=0) return 0;
    for(int tc=1;tc<=T;tc++){
        int P=ri(), Q=ri();
        if(P<0||Q<0) break;
        for(int i=1;i<=Q;i++) q[i]=ri();
        q[0]=0; q[Q+1]=P+1;
        for(int i=1;i<=Q;i++) for(int j=1;j<=Q;j++) dp[i][j]=0;
        for(int len=1; len<=Q; len++){
            for(int i=1;i+len-1<=Q;i++){
                int j=i+len-1;
                int seg=q[j+1]-q[i-1]-2;
                int best=0x3f3f3f3f;
                for(int k=i;k<=j;k++){
                    int left=(k-1>=i)?dp[i][k-1]:0;
                    int right=(k+1<=j)?dp[k+1][j]:0;
                    int v=left+right+seg;
                    if(v<best) best=v;
                }
                dp[i][j]=best;
            }
        }
        printf("Case #%d: %d\n", tc, Q>0?dp[1][Q]:0);
    }
    return 0;
}
