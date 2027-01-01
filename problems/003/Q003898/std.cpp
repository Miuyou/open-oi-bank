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
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a, b, c, d;
        read(a), read(b), read(c), read(d);
        int x = sgn(cross(a, b, c)), y = sgn(cross(a, b, d));
        int u = sgn(cross(c, d, a)), v = sgn(cross(c, d, b));
        if (x * y > 0 || u * v > 0)
            puts("Empty");
        else if (x || y || u || v)
            puts("Point");
        else
        {
            point l = max(min(a, b), min(c, d));
            point r = min(max(a, b), max(c, d));
            if (r < l)
                puts("Empty");
            else if (l < r)
                puts("Overlap");
            else
                puts("Point");
        }
    }
}
