long double getUndirectedAngle(ll x1, ll y1, ll x2, ll y2) {
    ll pE = x1 * x2 + y1 * y2;
    ll pC = abs(x1 * y2 - x2 * y1);
    long double ang = atan2l(pC, pE);
    return (ang * 180.000) / pi;
}
