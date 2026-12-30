#include <cstdio>
#include <cstring>
#include <algorithm>
int main(){int n;scanf("%d",&n);int cnt[26];for(int i=0;i<26;i++)cnt[i]=1000;for(int i=0;i<n;i++){char s[60];scanf("%s",s);int c[26]={0};for(int j=0;s[j];j++)c[s[j]-'a']++;for(int j=0;j<26;j++)cnt[j]=std::min(cnt[j],c[j]);}for(int j=0;j<26;j++)for(int k=0;k<cnt[j];k++)putchar('a'+j);putchar('\n');return 0;}
