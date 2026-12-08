#include <cstdio>
#include <cstring>
#include <vector>
int main(){static char line[4096];if(!fgets(line,sizeof(line),stdin))return 0;
std::vector<int> rolls;
int i=0,len=strlen(line);
while(i<len){while(i<len&&(line[i]==' '||line[i]=='\n'||line[i]=='\r'))i++;if(i>=len)break;
 int remain=10;int tokStart=i;
 while(i<len&&line[i]!=' '&&line[i]!='\n'&&line[i]!='\r'){
  if(line[i]=='/'){rolls.push_back(remain);remain=0;}
  else if(line[i]>='0'&&line[i]<='9'){int d=line[i]-'0';rolls.push_back(d);remain-=d;}
  i++;}
 (void)tokStart;}
int idx=0,sum=0;std::vector<int> per;
for(int frame=1;frame<=10;frame++){int sc=0;
 int r1=rolls[idx];
 if(r1==10){sc=10+rolls[idx+1]+rolls[idx+2];idx+=1;}
 else{int r2=rolls[idx+1];if(r1+r2==10){sc=10+rolls[idx+2];}else sc=r1+r2;idx+=2;}
 sum+=sc;per.push_back(sc);}
for(size_t k=0;k<per.size();k++)printf("%d%c",per[k],k+1<per.size()?' ':'\n');
int acc=0;for(size_t k=0;k<per.size();k++){acc+=per[k];printf("%d%c",acc,k+1<per.size()?' ':'\n');}
return 0;}
