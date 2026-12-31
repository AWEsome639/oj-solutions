#include <cstdio>
#include <cstring>
#include <vector>
int main(){
    int t;
    if(scanf("%d",&t)!=1)return 0;
    char buf[512];
    for(int tc=0;tc<t;tc++){
        int l;scanf("%d",&l);scanf("%s",buf);
        int T=-1,W=-1;
        for(int i=0;i<l;i++){if(buf[i]=='T')T=i;else if(buf[i]=='W')W=i;}
        int N=l;
        std::vector<std::vector<double> > M(N,std::vector<double>(N+1,0.0));
        for(int i=0;i<N;i++){
            if(i==W){M[i][i]=1.0;M[i][N]=0.0;continue;}
            M[i][i]=1.0;M[i][N]=1.0;
            int cnt=0;
            if(i>0)cnt++;
            if(i+1<N)cnt++;
            double p=1.0/(double)cnt;
            if(i>0)M[i][i-1]-=p;
            if(i+1<N)M[i][i+1]-=p;
        }
        for(int col=0;col<N;col++){
            int piv=col;
            for(int r=col+1;r<N;r++)if(M[r][col]>M[piv][col]||M[r][col]<-M[piv][col])if((M[r][col]<0?-M[r][col]:M[r][col])>(M[piv][col]<0?-M[piv][col]:M[piv][col]))piv=r;
            if(piv!=col)for(int k=col;k<=N;k++){double tmp=M[col][k];M[col][k]=M[piv][k];M[piv][k]=tmp;}
            double dv=M[col][col];
            for(int r=0;r<N;r++){
                if(r==col)continue;
                double f=M[r][col]/dv;
                if(f==0.0)continue;
                for(int k=col;k<=N;k++)M[r][k]-=f*M[col][k];
            }
        }
        double ans=M[T][N]/M[T][T];
        printf("%.12f\n",ans);
    }
    return 0;
}
