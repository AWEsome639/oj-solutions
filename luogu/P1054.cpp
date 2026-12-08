#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
typedef long long ll;
static const ll MOD=1000000007LL;
static const char*P;static ll av;
static ll pw(ll b,ll e){ll r=1;b%=MOD;while(e>0){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
static ll expr();
static ll prim(){while(*P==' ')P++;
 if(*P=='('){P++;ll v=expr();while(*P==' ')P++;if(*P==')')P++;return v%MOD;}
 if(*P=='a'){P++;return av%MOD;}
 ll v=0;while(*P>='0'&&*P<='9'){v=v*10+(*P-'0');P++;}return v%MOD;}
static ll power(){ll b=prim();while(true){while(*P==' ')P++;if(*P=='^'){P++;ll e=prim();b=pw(b,e);}else break;}return b;}
static ll term(){ll v=power();while(true){while(*P==' ')P++;if(*P=='*'){P++;ll r=power();v=v*r%MOD;}else break;}return v;}
static ll expr(){ll v=term();while(true){while(*P==' ')P++;if(*P=='+'){P++;v=(v+term())%MOD;}else if(*P=='-'){P++;v=(v-term()+MOD)%MOD;}else break;}return v;}
static ll eval(const char*s,ll a){P=s;av=a;return expr();}
int main(){static char base[128];if(!fgets(base,sizeof(base),stdin))return 0;
int n;if(scanf("%d",&n)!=1)return 0;int c;while((c=getchar())!=EOF&&c!='\n'){}
ll pts[4]={2,3,10007,1000003};
std::string ans;
for(int i=0;i<n;i++){static char buf[128];if(!fgets(buf,sizeof(buf),stdin))break;bool ok=true;
 for(int t=0;t<4;t++){ll A=eval(base,pts[t]);ll B=eval(buf,pts[t]);if(A!=B){ok=false;break;}}
 if(ok)ans+=(char)('A'+i);}
printf("%s\n",ans.c_str());return 0;}
