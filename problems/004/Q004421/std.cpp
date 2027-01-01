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
struct frac
{
    long long a, b;
};
bool operator<(frac x, frac y)
{
    return (__int128)x.a * y.b < (__int128)y.a * x.b;
}
void print(frac x)
{
    long long g = gcd(x.a, x.b);
    printf("%lld/%lld", x.a / g, x.b / g);
}
long long value(point p, point u)
{
    return p.x * u.x + p.y * u.y;
}
point a[200005], b[200005];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    for (int i = 0; i < m; ++i)
        read(b[i]);
    if (cross(a[0], a[1], a[2]) < 0)
        reverse(a, a + n);
    if (cross(b[0], b[1], b[2]) < 0)
        reverse(b, b + m);
    frac ans = {LLONG_MAX, 1};
    int j = 0;
    for (int i = 0; i < m; ++i)
    {
        point p = b[i], q = b[(i + 1) % m], u = {q.y - p.y, p.x - q.x};
        if (!i)
        {
            for (int k = 1; k < n; ++k)
                if (value(a[k], u) > value(a[j], u))
                    j = k;
        }
        while (value(a[(j + 1) % n], u) >= value(a[j], u))
            j = (j + 1) % n;
        ans = min(ans, frac{value(p, u), value(a[j], u)});
    }
    print(ans);
}
