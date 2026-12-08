#include <cstdio>
#include <string>
static const char*w1[]={"","one","two","three","four","five","six","seven","eight","nine","ten","eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen"};
static const char*w10[]={"","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety"};
int main(){int n;if(scanf("%d",&n)!=1)return 0;
if(n==0){printf("zero\n");return 0;}
int orig=n;std::string out;
auto low=[&](int v,std::string &s){if(v<20)s+=w1[v];else{s+=w10[v/10];if(v%10){s+=" ";s+=w1[v%10];}}};
int th=n/1000;n%=1000;int hu=n/100;n%=100;int hun_val=hu;
if(th){out+=w1[th];out+=" thousand";}
if(hu){if(!out.empty())out+=" ";out+=w1[hu];out+=" hundred";}
bool needAnd=false;
if(orig%1000!=0&&n>0){if(hun_val==0||(orig%100)<=10)needAnd=true;}
if(needAnd){if(!out.empty())out+=" ";out+="and";}
if(n>0){if(!out.empty())out+=" ";low(n,out);}
printf("%s\n",out.c_str());return 0;}
