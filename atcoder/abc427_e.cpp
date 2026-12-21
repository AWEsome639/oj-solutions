#include <bits/stdc++.h>
using namespace std;
struct RS{int a,b,d;};
int main(){int H,W;if(scanf("%d %d",&H,&W)!=2)return 0;vector<string>S(H);for(int i=0;i<H;i++)cin>>S[i];
 int Tr=-1,Tc=-1;int trash[12][12]={0};
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){ if(S[i][j]=='T'){Tr=i;Tc=j;} else if(S[i][j]=='#') trash[i][j]=1; }
 int ps[13][13]={0};for(int i=0;i<H;i++)for(int j=0;j<W;j++)ps[i+1][j+1]=ps[i][j+1]+ps[i+1][j]-ps[i][j]+trash[i][j];
 auto rectCount=[&](int r1,int r2,int c1,int c2){ if(r1>r2||c1>c2)return 0; return ps[r2+1][c2+1]-ps[r1][c2+1]-ps[r2+1][c1]+ps[r1][c1]; };
 vector<RS> rstates; static int rIdx[12][12][25]; memset(rIdx,-1,sizeof(rIdx));
 for(int a=0;a<H;a++)for(int b=0;a+b<=H-1;b++)for(int d=-a;d<=b;d++){ rIdx[a][b][d+12]=(int)rstates.size(); rstates.push_back({a,b,d}); }
 vector<RS> cstates; static int cIdx[12][12][25]; memset(cIdx,-1,sizeof(cIdx));
 for(int a=0;a<W;a++)for(int b=0;a+b<=W-1;b++)for(int d=-a;d<=b;d++){ cIdx[a][b][d+12]=(int)cstates.size(); cstates.push_back({a,b,d}); }
 int R=rstates.size(),Cn=cstates.size();
 int GOAL=R*Cn;
 vector<int> dist((size_t)R*Cn+1,-1); deque<int> q;
 int s0=rIdx[0][0][12]*Cn+cIdx[0][0][12]; dist[s0]=0; q.push_back(s0);
 while(!q.empty()){ int s=q.front();q.pop_front();
   if(s==GOAL){ printf("%d\n",dist[s]); return 0; }
   int r=s/Cn,c=s%Cn; RS rs=rstates[r],cs=cstates[c];
   int a=rs.a,b=rs.b,dr=rs.d,ce=cs.a,de=cs.b,dc=cs.d;
   if(rectCount(a,H-1-b,ce,W-1-de)==0){ printf("%d\n",dist[s]); return 0; }
   int nd=dist[s]+1;
   for(int k=0;k<4;k++){ int na=a,nb=b,ndr=dr,nc=ce,nde=de,ndc=dc;
     if(k==0)ndr--; else if(k==1)ndr++; else if(k==2)ndc--; else ndc++;
     if(k<2){ if(ndr<-a)na=-ndr; if(ndr>b)nb=ndr; if(na+nb>H-1){ if(dist[GOAL]==-1){ dist[GOAL]=nd; q.push_back(GOAL);} continue; } }
     else { if(ndc<-ce)nc=-ndc; if(ndc>de)nde=ndc; if(nc+nde>W-1){ if(dist[GOAL]==-1){ dist[GOAL]=nd; q.push_back(GOAL);} continue; } }
     int ti=Tr-ndr,tj=Tc-ndc;
     if(ti>=0&&ti<H&&tj>=0&&tj<W&&trash[ti][tj]&&ti>=na&&ti<=H-1-nb&&tj>=nc&&tj<=W-1-nde) continue;
     int nr=rIdx[na][nb][ndr+12],ncol=cIdx[nc][nde][ndc+12]; int ns=nr*Cn+ncol;
     if(dist[ns]==-1){ dist[ns]=nd; q.push_back(ns); }
   }
 }
 printf("-1\n"); return 0;}
