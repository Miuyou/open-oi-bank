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
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a, b, c, d;
        read(a), read(b), read(c), read(d);
        long long x = b.x - a.x, y = b.y - a.y;
        long long u = d.x - c.x, v = d.y - c.y;
        long long p = c.x - a.x, r = c.y - a.y;
        int z = sgn(x * v - y * u);
        int s = sgn(p * y - r * x), t = sgn(p * v - r * u);
        if (z)
            puts(s * z >= 0 && t * z >= 0 ? "Point" : "Empty");
        else if (s)
            puts("Empty");
        else if (x * u + y * v > 0)
            puts("Ray");
        else
        {
            long long w = x * p + y * r;
            if (w > 0)
                puts("Segment");
            else if (!w)
                puts("Point");
            else
                puts("Empty");
        }
    }
}
