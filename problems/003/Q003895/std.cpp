#include <bits/stdc++.h>
using namespace std;
long long a, b, u, v;
long long side(long long x, long long y)
{
    return u * (y - b) - v * (x - a);
}
int main()
{
    int n;
    long long c, d;
    cin >> n >> a >> b >> c >> d;
    u = c - a, v = d - b;
    int cut = 0, endpt = 0, same = 0, miss = 0;
    while (n--)
    {
        long long x, y, p, q;
        scanf("%lld%lld%lld%lld", &x, &y, &p, &q);
        long long f = side(x, y), g = side(p, q);
        if (!f && !g)
            ++same;
        else if (!f || !g)
            ++endpt;
        else if ((f < 0) != (g < 0))
            ++cut;
        else
            ++miss;
    }
    cout << cut << " " << endpt << " " << same << " " << miss;
}
