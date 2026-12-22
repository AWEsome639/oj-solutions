#include <bits/stdc++.h>
using namespace std;
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 vector<string>B1(H,string(W,'.'));
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){if(S[i][j]!='.')continue;bool nb=false;for(int di=-1;di<=1&&!nb;di++)for(int dj=-1;dj<=1;dj++){if(!di&&!dj)continue;int a=i+di,b=j+dj;if(a>=0&&a<H&&b>=0&&b<W&&S[a][b]=='#'){nb=true;break;}}if(nb)B1[i][j]='#';}
 vector<int> d((size_t)H*W,-1);vector<int> q;q.reserve((size_t)H*W);
 for(int i=0;i<H;i++)for(int j=0;j<W;j++)if(B1[i][j]=='#'){d[(size_t)i*W+j]=0;q.push_back(i*W+j);}
 for(size_t h=0;h<q.size();h++){int id=q[h];int i=id/W,j=id%W;for(int di=-1;di<=1;di++)for(int dj=-1;dj<=1;dj++){if(!di&&!dj)continue;int a=i+di,b=j+dj;if(a<0||a>=H||b<0||b>=W)continue;size_t nid=(size_t)a*W+b;if(d[nid]==-1){d[nid]=d[id]+1;q.push_back((int)nid);}}}
 string out;out.reserve((size_t)H*(W+1));
 for(int i=0;i<H;i++){for(int j=0;j<W;j++)out+=(d[(size_t)i*W+j]%2==1)?'#':'.';out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
