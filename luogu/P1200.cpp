#include <cstdio>
#include <cstring>
static long long calc(const char*s){long long r=1;for(int i=0;s[i];i++)if(s[i]>='A'&&s[i]<='Z')r=r*(s[i]-'A'+1)%47;return r;}
int main(){static char a[64],b[64];if(scanf("%s",a)!=1)return 0;if(scanf("%s",b)!=1)return 0;
printf("%s\n",(calc(a)==calc(b))?"GO":"STAY");return 0;}
