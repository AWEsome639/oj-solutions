#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;bool first=true;while(t--){int r,c,s;scanf("%d %d %d",&r,&c,&s);int w=2*s;vector<string> rows(w,string(w,'.'));
 for(int i=0;i<w;i++){if(i<s){int L=s-1-i,R=s+i;rows[i][L]='/';rows[i][R]='\\';for(int j=L+1;j<R;j++)rows[i][j]='.';}else{int j=i-s;int L=j,R=w-1-j;rows[i][L]='\\';rows[i][R]='/';for(int k=L+1;k<R;k++)rows[i][k]='.';}}
 if(!first)printf("\n");first=false;
 for(int b=0;b<r;b++){for(int i=0;i<w;i++){for(int k=0;k<c;k++)fputs(rows[i].c_str(),stdout);putchar('\n');}}
 }return 0;}
