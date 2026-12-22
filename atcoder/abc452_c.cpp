#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>A(N),B(N);for(int i=0;i<N;i++)scanf("%d %d",&A[i],&B[i]);
 int M;scanf("%d",&M);vector<string>S(M);for(int i=0;i<M;i++)cin>>S[i];
 static bool has[11][11][26];memset(has,0,sizeof(has));
 for(int i=0;i<M;i++){int L=S[i].size();if(L>10)continue;for(int b=1;b<=L;b++)has[L][b][S[i][b-1]-'a']=true;}
 string out;out.reserve((size_t)M*4);
 for(int i=0;i<M;i++){bool ok=((int)S[i].size()==N);if(ok){for(int r=0;r<N;r++){if(!has[A[r]][B[r]][S[i][r]-'a']){ok=false;break;}}}out+=ok?"Yes\n":"No\n";}
 fputs(out.c_str(),stdout);return 0;}
