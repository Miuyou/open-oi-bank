#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
void read(point &a)
{
    scanf("%lld%lld", &a.x, &a.y);
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
int main()
{
    long long l, b, r, t;
    int q;
    cin >> l >> b >> r >> t >> q;
    while (q--)
    {
        point a, c;
        read(a), read(c);
        long long x = min(a.x, c.x), y = min(a.y, c.y);
        long long u = max(a.x, c.x), v = max(a.y, c.y);
        long long lo = LLONG_MAX, hi = LLONG_MIN;
        for (long long i : {l, r})
        {
            for (long long j : {b, t})
            {
                long long z = cross(a, c, {i, j});
                lo = min(lo, z);
                hi = max(hi, z);
            }
        }
        if (x > r || u < l || y > t || v < b || lo > 0 || hi < 0)
            puts("Miss");
        else if (x < r && u > l && y < t && v > b && lo < 0 && hi > 0)
            puts("Inside");
        else
            puts("Touch");
    }
}
