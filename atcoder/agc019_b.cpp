#include <bits/stdc++.h>
using namespace std;
int main(){string a;if(!(cin>>a))return 0;long long n=a.size();long long tot=n*(n+1)/2;long long cnt[26]={0};for(char c:a)cnt[c-'a']++;for(int i=0;i<26;i++)tot-=cnt[i]*(cnt[i]+1)/2;printf("%lld\n",tot+1);return 0;}
