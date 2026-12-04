__int128 boxSolutions(ll a, ll b, ll c, ll xl, ll xr, ll yl, ll yr) {
    ll u,v,g=exgcd(a,b,u,v); if (c%g) return 0;  // a,b 都是正数
    using I=__int128;
    I x=I(u)*(c/g), y=I(v)*(c/g), dx=b/g, dy=a/g;
    auto floorD=[](I s,I d) { return s/d-(s%d<0); };  // 除数为正，余数为负时商再减一
    auto ceilD=[](I s,I d) { return s/d+(s%d>0); };
    I lo=max(ceilD(xl-x,dx),ceilD(y-yr,dy));
    I hi=min(floorD(xr-x,dx),floorD(y-yl,dy));
    return max(I(0),hi-lo+1);
}
