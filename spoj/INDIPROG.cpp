#include <bits/stdc++.h>
typedef long long ll;
int main(){
 char buf[32];
 while(true){
  ll M,N; if(scanf("%lld %lld",&M,&N)!=2) break;
  if(M==-1&&N==-1) break;
  ll tm=20*M, tn=100*M;
  int K=0; ll bd=-1;
  for(int k=0;k<=20;k++){ ll d=(ll)k*N-tm; if(d<0)d=-d; if(bd<0||d<=bd){bd=d;K=k;} }
  int P=0; ll bp=-1;
  for(int p=0;p<=100;p++){ ll d=(ll)p*N-tn; if(d<0)d=-d; if(bp<0||d<=bp){bp=d;P=p;} }
  int len=snprintf(buf,sizeof(buf),"%d%%",P);
  int pad=20-len; if(pad<0)pad=0;
  int left=(pad+1)/2;
  std::string disp(20,'-');
  for(int i=0;i<K&&i<20;i++) disp[i]='*';
  for(int i=0;i<len&&left+i<20;i++) disp[left+i]=buf[i];
  printf("%s\n",disp.c_str());
 }
 return 0;
}
