def me(b,e,m):
    r=1
    while e:
        if e&1:r=r*b%m
        b=b*b%m;e//=2
    return r
def calc(n,m,p,q):
    l=0;r=p
    while r>l:
        mid=(l+r)//2
        if me(n,2**mid*5**q,m)==1:r=mid
        else:l=mid+1
    res=2**l;l=0;r=q
    while r>l:
        mid=(l+r)//2
        if me(n,res*5**mid,m)==1:r=mid
        else:l=mid+1
    return res*5**l
while 1:
    try:n,k=map(int,input().split())
    except:break
    p=q=0;r=n
    while r%2==0:p+=1;r//=2
    while r%5==0:q+=1;r//=5
    if 1<=p<k or 1<=q<k:print(-1);continue
    if p>=k and q>=k:print(1);continue
    if p==0 and q==0:m=10**k;p=k+1;q=k-1
    elif p==0:m=2**k;p=k-1;q=0
    else:m=5**k;p=2;q=k-1
    print(calc(n,m,p,q))
