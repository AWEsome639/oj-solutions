#include <bits/stdc++.h>
using namespace std;
int main(){
 int t; if(scanf("%d",&t)!=1) return 0;
 int c; while((c=getchar())!='\n'&&c!=EOF);
 while(t--){
   long long val=0; bool first=true; char op=0;
   while(true){ c=getchar(); if(c==EOF||c=='=') break; if(c==' '||c=='\n'||c=='\r'||c=='\t') continue;
     if(c>='0'&&c<='9'){ long long num=c-'0'; while((c=getchar())>='0'&&c<='9') num=num*10+(c-'0'); ungetc(c,stdin);
        if(first){ val=num; first=false; } else { if(op=='+')val+=num; else if(op=='-')val-=num; else if(op=='*')val*=num; else if(op=='/')val/=num; }
     } else { op=(char)c; }
   }
   if(!first) printf("%lld\n",val);
 }
 return 0;
}
