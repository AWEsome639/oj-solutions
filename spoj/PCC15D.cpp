#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll parse_cents(const string&s){size_t p=s.find('.');if(p==string::npos)return stoll(s)*100;ll whole=stoll(s.substr(0,p));string frac=s.substr(p+1);while(frac.size()<2)frac+='0';ll f=(frac[0]-'0')*10+(frac[1]-'0');return whole*100+f;}
int main(){int T;if(scanf("%d",&T)!=1)return 0;for(int z=1;z<=T;z++){int N;scanf("%d",&N);long long totU=0,gstU=0;for(int i=0;i<N;i++){char name[256],rate[16];long long qty;char price[64];scanf("%s %lld %s %s",name,&qty,price,rate);ll pc=parse_cents(price);ll base=pc*qty*100;ll g=0;if(strcmp(rate,"SR")==0)g=pc*qty*6;totU+=base+g;gstU+=g;}ll totC=(totU+50)/100;ll gstC=(gstU+50)/100;printf("Case #%d:\nTotal Amount Include GST: %lld.%02lld\nTotal Amount GST Paid: %lld.%02lld\n",z,totC/100,totC%100,gstC/100,gstC%100);}return 0;}
