#include <cstdio>
int main(){int K;if(scanf("%d",&K)!=1)return 0;
 while(K--){int A,B,N,M;scanf("%d %d %d %d",&A,&B,&N,&M);
  int x[105],y[105];char d[105];char face[105];
  static int occ[105][105];
  for(int i=1;i<=N;i++){char s[4];scanf("%d %d %s",&x[i],&y[i],s);d[i]=s[0];}
  for(int i=0;i<=A+1;i++)for(int j=0;j<=B+1;j++)occ[i][j]=0;
  for(int i=1;i<=N;i++)occ[x[i]][y[i]]=i;
  int crashed=0;
  for(int q=0;q<M;q++){int r,k;char act[4];scanf("%d %s %d",&r,act,&k);
   if(crashed)continue;
   char a=act[0];
   for(int s=0;s<k&&!crashed;s++){
    if(a=='L'){d[r]=(d[r]=='N')?'W':(d[r]=='W')?'S':(d[r]=='S')?'E':'N';}
    else if(a=='R'){d[r]=(d[r]=='N')?'E':(d[r]=='E')?'S':(d[r]=='S')?'W':'N';}
    else{
     int nx=x[r],ny=y[r];
     if(d[r]=='N')ny++;else if(d[r]=='S')ny--;else if(d[r]=='E')nx++;else nx--;
     if(nx<1||nx>A||ny<1||ny>B){printf("Robot %d crashes into the wall\n",r);crashed=1;break;}
     if(occ[nx][ny]){printf("Robot %d crashes into robot %d\n",r,occ[nx][ny]);crashed=1;break;}
     occ[x[r]][y[r]]=0;x[r]=nx;y[r]=ny;occ[nx][ny]=r;
    }
   }
  }
  if(!crashed)puts("OK");
 }
 return 0;}
