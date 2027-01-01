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
    int q;
    cin >> q;
    point a, b, c;
    read(a), read(b), read(c);
    while (q--)
    {
        point p;
        read(p);
        long long x = cross(a, b, p), y = cross(b, c, p), z = cross(c, a, p);
        if (min({x, y, z}) < 0 && max({x, y, z}) > 0)
            puts("Out");
        else if (!x || !y || !z)
            puts("On");
        else
            puts("In");
    }
}
