#include <bits/stdc++.h>
using namespace std;
int main(){string s;if(!(cin>>s))return 0;int n=s.size();for(int i=0;i+1<n;i++)if(s[i]==s[i+1]){printf("%d %d\n",i+1,i+2);return 0;}for(int i=0;i+2<n;i++)if(s[i]==s[i+2]){printf("%d %d\n",i+1,i+3);return 0;}printf("-1 -1\n");return 0;}
