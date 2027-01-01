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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a, b, u, v;
        long long s;
        read(a);
        read(b);
        read(u);
        read(v);
        scanf("%lld", &s);
        point t = {v.x - u.x, v.y - u.y};
        long long g = gcd(t.x, t.y);
        if (g)
            t.x /= g, t.y /= g;
        long long c = cross(a, b, u), d = cross({b.x - a.x, b.y - a.y}, t);
        if (!d)
        {
            printf("%lld\n", abs(c) == s ? g + 1 : 0);
            continue;
        }
        int ans = 0;
        if ((s - c) % d == 0 && (s - c) / d >= 0 && (s - c) / d <= g)
            ++ans;
        if (s && (-s - c) % d == 0 && (-s - c) / d >= 0 && (-s - c) / d <= g)
            ++ans;
        printf("%d\n", ans);
    }
}
