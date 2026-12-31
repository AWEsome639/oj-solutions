#include <bits/stdc++.h>
using namespace std;
double dp[101][101][101];
double f(int a,int b,int c){if(a>=100||b>=100||c>=100)return 0;double&r=dp[a][b][c];if(r>=0)return r;double s=a+b+c;r=1.0+(double)a/s*f(a+1,b,c)+(double)b/s*f(a,b+1,c)+(double)c/s*f(a,b,c+1);return r;}
int main(){int a,b,c;cin>>a>>b>>c;for(int i=0;i<101;i++)for(int j=0;j<101;j++)for(int k=0;k<101;k++)dp[i][j][k]=-1;printf("%.10f\n",f(a,b,c));}
