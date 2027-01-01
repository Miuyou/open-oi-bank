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
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
bool cut(point a, point b, point c, point d)
{
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 && sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}
bool nearseg(point a, point b, point p, long long r)
{
    if (dot(a, b, p) <= 0)
        return dis(a, p) <= r * r;
    if (dot(b, a, p) <= 0)
        return dis(b, p) <= r * r;
    long long z = cross(a, b, p);
    return (__int128)z * z <= (__int128)r * r * dis(a, b);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a, b, c, d;
        long long r;
        read(a), read(b), read(c), read(d);
        scanf("%lld", &r);
        bool ok = cut(a, b, c, d) || nearseg(a, b, c, r) || nearseg(a, b, d, r) || nearseg(c, d, a, r) || nearseg(c, d, b, r);
        puts(ok ? "Yes" : "No");
    }
}
