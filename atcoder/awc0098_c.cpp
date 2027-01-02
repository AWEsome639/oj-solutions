#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,M; if(!(cin>>N>>M)) return 0;
 string S,T; cin>>S>>T;
 vector<int> pi(M,0);
 for(int i=1;i<M;i++){ int j=pi[i-1]; while(j>0 && T[i]!=T[j]) j=pi[j-1]; if(T[i]==T[j]) j++; pi[i]=j; }
 long long cnt=0; int j=0;
 for(int i=0;i<N;i++){ while(j>0 && S[i]!=T[j]) j=pi[j-1]; if(S[i]==T[j]) j++; if(j==M){ cnt++; j=0; } }
 cout<< (long long)N - cnt*(long long)(M-1) <<"\n"; return 0;}
