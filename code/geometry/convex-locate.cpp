int convexLocate(const vector<Pt>& h, Pt q) {
    int n=sz(h);
    if (n==0) return -1;
    if (n<=2) return onSeg(h.front(),h.back(),q) ? 0 : -1;
    Pt o=h[0]; int a=side(o,h[1],q), b=side(o,h.back(),q);
    if (a<0 || b>0) return -1;
    if (!a) return onSeg(o,h[1],q) ? 0 : -1;
    if (!b) return onSeg(o,h.back(),q) ? 0 : -1;
    int l=1,r=n-1;
    while (r-l>1) {
        int m=midpoint(l,r);
        if (side(o,h[m],q)>=0) l=m; else r=m;
    }
    return side(h[l],h[r],q);  // 只剩扇区的外边，即凸包的一条边
}
