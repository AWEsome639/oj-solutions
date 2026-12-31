#include <cstdio>
#include <vector>
#include <string>
#include <iostream>
int main(){int N,K;std::string s;std::cin>>N>>K>>s;
std::vector<int> cnt;std::vector<int> one; // runs: value, len
int i=0;std::vector<int> val;
while(i<N){int j=i;while(j<N&&s[j]==s[i])j++;val.push_back(s[i]-'0');cnt.push_back(j-i);i=j;}
int m=(int)cnt.size();
// start with zeros
int ans=0;int zeros=0;
if(val[0]==0){zeros=1;}
// prefix
std::vector<int> len(m+1,0);for(int q=0;q<m;q++)len[q+1]=len[q]+cnt[q];
int l=0;
for(int r=0;r<m;r++){}
// sliding window over runs: keep at most K zero-runs
int zc=0;int L=0;
for(int R=0;R<m;R++){
 if(val[R]==0)zc++;
 while(zc>K){if(val[L]==0)zc--;L++;}
 int tot=len[R+1]-len[L];
 if(tot>ans)ans=tot;
}
printf("%d\n",ans);return 0;}