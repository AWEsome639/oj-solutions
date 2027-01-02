#include <bits/stdc++.h>
using namespace std;
int main(){ int n; if(scanf("%d",&n)!=1) return 0; string s,t; cin>>s>>t;
  int cs[26]={0}, ct[26]={0};
  for(char c:s) cs[c-'a']++; for(char c:t) ct[c-'a']++;
  for(int i=0;i<26;i++) if(cs[i]!=ct[i]){ printf("-1\n"); return 0; }
  int i=n-1, j=n-1;
  while(i>=0 && j>=0){ if(s[i]==t[j]){ i--; j--; } else j--; }
  printf("%d\n", i+1);
  return 0; }
