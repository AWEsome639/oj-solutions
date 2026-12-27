#include<bits/stdc++.h>
using namespace std;
int per(string s){int n=s.size();if(!n)return 0;for(int p=1;p<=n;p++){if(n%p)continue;int ok=1;for(int i=p;i<n;i++)if(s[i]!=s[i%p]){ok=0;break;}if(ok)return p;}return n;}
int main(){int T;string S;cin>>T;while(T--){cin>>S;int L=S.size(),r=99;for(int m=0;m<(1<<(L-1));m++){string A(1,S[0]),B;for(int i=1;i<L;i++)(m>>(i-1)&1?B:A)+=S[i];r=min(r,per(A)+per(B));}cout<<r<<"\n";}}
