#include <bits/stdc++.h>
using namespace std;
static char buf[1000005];
int main(){
 int t; scanf("%d",&t);
 while(t--){
   scanf("%s", buf);
   int L=strlen(buf);
   string s(buf);
   int mid=(L-1)/2;
   string p=s;
   for(int i=0;i<=mid;i++) p[L-1-i]=p[i];
   if(p>s){ printf("%s\n",p.c_str()); continue; }
   int i=mid;
   while(i>=0 && s[i]=='9'){ s[i]='0'; i--; }
   if(i<0){
     string r(L+1,'0'); r[0]='1'; r[L]='1'; printf("%s\n", r.c_str()); continue;
   }
   s[i]++;
   for(int j=0;j<=mid;j++) s[L-1-j]=s[j];
   printf("%s\n",s.c_str());
 }
 return 0;
}
