#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){char A[128];string s;if(scanf("%s",A)!=1)break;if(!(cin>>s))break;bool kn[26]={0};for(char*c=A;*c;c++)kn[*c-'a']=true;long long tot=0;for(char ch:s){int k=ch-'a';if(kn[k])tot+=50;else{tot+=150;kn[k]=true;}}printf("%lld\n",tot);}return 0;}
