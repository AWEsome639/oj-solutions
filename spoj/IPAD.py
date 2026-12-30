d=open(0).read().split()[1:]
while d:a,b=map(int,d[:2]);d=d[2:];x=a*b-a-b;print((x+1)//2,x)
