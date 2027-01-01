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
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a, b, p;
        read(a), read(b), read(p);
        long long x, y = 1;
        if (dot(a, p, b) <= 0)
            x = dis(a, p);
        else if (dot(b, p, a) <= 0)
            x = dis(b, p);
        else
        {
            long long z = cross(a, b, p);
            x = z * z;
            y = dis(a, b);
        }
        long long d = gcd(x, y);
        printf("%lld/%lld\n", x / d, y / d);
    }
}
