#include <cstdio>
#include <vector>
#include <string>
int main(){int N,Q;scanf("%d %d",&N,&Q);std::vector<std::string>g(N);char buf[505];for(int i=0;i<N;i++){scanf("%s",buf);g[i]=buf;}
 int M=N-1;std::vector<std::vector<int>>pre(M+1,std::vector<int>(M+1,0));
 for(int r=0;r<M;r++)for(int c=0;c<M;c++){int ok=(g[r][c]=='.'&&g[r][c+1]=='.'&&g[r+1][c]=='.'&&g[r+1][c+1]=='.')?1:0;pre[r+1][c+1]=ok+pre[r][c+1]+pre[r+1][c]-pre[r][c];}
 for(int q=0;q<Q;q++){int U,D,L,R;scanf("%d %d %d %d",&U,&D,&L,&R);int r1=U-1,r2=D-2,c1=L-1,c2=R-2;long long s=pre[r2+1][c2+1]-pre[r1][c2+1]-pre[r2+1][c1]+pre[r1][c1];printf("%lld\n",s);}return 0;}
