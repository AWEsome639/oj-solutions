#include <bits/stdc++.h>
using namespace std;
int main(){int m,n;if(scanf("%d %d",&m,&n)!=2)return 0;bool reach[26][26]={false};for(int i=0;i<26;i++)reach[i][i]=true;
 for(int i=0;i<m;i++){char a,b;scanf(" %c %c",&a,&b);reach[a-'a'][b-'a']=true;}
 for(int k=0;k<26;k++)for(int i=0;i<26;i++)if(reach[i][k])for(int j=0;j<26;j++)if(reach[k][j])reach[i][j]=true;
 string out;char w1[64],w2[64];
 for(int q=0;q<n;q++){scanf("%s %s",w1,w2);bool ok=strlen(w1)==strlen(w2);if(ok){for(size_t i=0;w1[i];i++)if(!reach[w1[i]-'a'][w2[i]-'a']){ok=false;break;}}out+=ok?"yes\n":"no\n";}
 fputs(out.c_str(),stdout);return 0;}
