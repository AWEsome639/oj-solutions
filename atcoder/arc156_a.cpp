#include <cstdio>
int main(){int T;if(scanf("%d",&T)!=1)return 0;
while(T--){int n;char s[200005];scanf("%d %s",&n,s);
 int cnt=0;for(int i=0;i<n;i++) if(s[i]=='1') cnt++;
 if(cnt%2){ printf("-1\n"); continue; }
 if(cnt==0){ printf("0\n"); continue; }
 if(cnt>2){ printf("%d\n",cnt/2); continue; }
 int p=-1,q=-1;
 for(int i=0;i<n;i++) if(s[i]=='1'){ if(p<0)p=i; else q=i; }
 if(q-p>=2){ printf("1\n"); }
 else { if(p>=2||q+2<=n-1){ printf("2\n"); } else if(n==4){ printf("3\n"); } else { printf("-1\n"); } }
}
return 0;}
