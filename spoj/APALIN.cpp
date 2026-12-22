#include <bits/stdc++.h>
using namespace std;
static char s[10005];
static unsigned short prev_[10005], cur_[10005];
int main(){int n;if(scanf("%d",&n)!=1)return 0;int c=getchar();while(c!='\n'&&c!=EOF)c=getchar();if(!fgets(s,10005,stdin)){s[0]=0;}int L=strlen(s);if(L>0&&s[L-1]=='\n')s[--L]=0;if(L>0&&s[L-1]=='\r')s[--L]=0;
 memset(prev_,0,sizeof(prev_));
 for(int i=L-1;i>=0;i--){cur_[i]=1;for(int j=i+1;j<L;j++){if(s[i]==s[j]){unsigned short inner=(j>=i+2)?prev_[j-1]:0;cur_[j]=inner+2;}else{unsigned short a=prev_[j];unsigned short b=cur_[j-1];cur_[j]=a>b?a:b;}}memcpy(prev_,cur_,sizeof(unsigned short)*(L+1));}
 printf("%d\n",n-(int)prev_[L-1]);return 0;}
