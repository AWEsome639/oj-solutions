#include <bits/stdc++.h>
using namespace std;
int main(){int n;while(scanf("%d",&n)==1&&n){char s[505];scanf("%s",s);int L=strlen(s),rows=L/n;vector<string> g(rows,string(n,' '));for(int r=0;r<rows;r++)for(int c=0;c<n;c++){int idx=r*n+c;int col=(r%2==0)?c:n-1-c;g[r][col]=s[idx];}for(int c=0;c<n;c++)for(int r=0;r<rows;r++)putchar(g[r][c]);putchar('\n');}return 0;}
