#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;int n=s.size();long long ans=0;int i=0;
 while(i<n){int j=i;while(j<n&&s[j]==s[i])j++;
   if(j<n&&s[j]==s[i]+1){int k=j;while(k<n&&s[k]==s[j])k++;ans+=min(j-i,k-j);}
   i=j;}
 printf("%lld\n",ans);return 0;}
