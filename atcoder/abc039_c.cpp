#include <cstdio>
#include <cstring>
int main(){char s[64];if(scanf("%s",s)!=1)return 0;
const char* base="WBWBWWBWBWBW";
const char* names[12]={"Do","","Re","","Mi","Fa","","So","","La","","Si"};
for(int r=0;r<12;r++){ bool ok=true; for(int k=0;k<20;k++) if(s[k]!=base[(r+k)%12]){ ok=false; break; }
 if(ok){ printf("%s\n",names[r]); return 0; } }
return 0;}
