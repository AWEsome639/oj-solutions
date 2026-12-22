#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve(1<<20);
 while(T--){string S;cin>>S;int n=S.size();int cnt[26]={0};for(int i=0;i<n;i++)cnt[S[i]-'a']++;
  int mx=0;for(int c=0;c<26;c++)if(cnt[c]>mx)mx=cnt[c];
  if(2*mx>n+1){out+="No\n";continue;}
  vector<int> ord;for(int c=0;c<26;c++)if(cnt[c])ord.push_back(c);
  sort(ord.begin(),ord.end(),[&](int a,int b){return cnt[a]>cnt[b];});
  string res(n,' ');int pos=0;
  for(size_t k=0;k<ord.size();k++){int c=ord[k];for(int t=0;t<cnt[c];t++){res[pos]=(char)('a'+c);pos+=2;if(pos>=n)pos=1;}}
  out+="Yes\n";out+=res;out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
