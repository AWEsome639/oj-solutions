#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;string S;cin>>N>>K>>S;
 vector<char> fixedO(N,0), blocked(N,0);
 for(int i=0;i<N;i++) if(S[i]=='o') fixedO[i]=1;
 int cntO=0; for(int i=0;i<N;i++) if(fixedO[i]) cntO++;
 for(int i=0;i<N;i++) if(S[i]=='?'){ if((i>0&&fixedO[i-1])||(i+1<N&&fixedO[i+1])) blocked[i]=1; }
 long long need=K-cntO;
 // segments of free '?'
 vector<pair<int,int>> segs; // (start,len)
 for(int i=0;i<N;i++){ if(S[i]=='?'&&!blocked[i]){ int j=i; while(j<N&&S[j]=='?'&&!blocked[j]) j++; segs.push_back({i,j-i}); i=j-1; } }
 long long Mtot=0; for(auto&s:segs) Mtot += (s.second+1)/2;
 vector<char> ans(N);
 for(int i=0;i<N;i++){ if(S[i]=='o') ans[i]='o'; else if(S[i]=='.'||blocked[i]) ans[i]='.'; else ans[i]='?'; }
 for(auto&s:segs){ int st=s.first, L=s.second; long long segCap=(L+1)/2; long long otherCap=Mtot-segCap;
   for(int j=1;j<=L;j++){
     long long lft= j>=2 ? (j-2) : 0; // positions 1..j-2
     long long rgt= (L-j-1)>0 ? (L-j-1) : 0;
     long long capO = otherCap + 1 + (lft+1)/2 + (rgt+1)/2;
     long long capDot = otherCap + ( (j-1)+1 )/2*0; // placeholder
     long long lftD = j-1, rgtD = L-j;
     capDot = otherCap + (lftD+1)/2 + (rgtD+1)/2;
     bool canO = (need>=1 && need<=capO);
     bool canDot = (need<=capDot);
     char ch;
     if(canO&&canDot) ch='?'; else if(canO) ch='o'; else ch='.';
     ans[st+j-1]=ch;
   }
 }
 for(int i=0;i<N;i++) putchar(ans[i]); putchar('\n');
 return 0;}
