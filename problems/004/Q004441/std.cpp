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
point operator-(point a, point b)
{
    return {a.x - b.x, a.y - b.y};
}
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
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
int n;
point a[105];
frac best = {LLONG_MAX, 1};
long long norm2(point p)
{
    return p.x * p.x + p.y * p.y;
}
void check(point o, long long x, long long y, long long d)
{
    if (!d)
        return;
    long long r = x * x + y * y;
    frac f = {r, d * d};
    if (!(f < best))
        return;
    for (int i = 1; i <= n; ++i)
    {
        point p = a[i] - o;
        if (norm2({p.x * d - x, p.y * d - y}) > r)
            return;
    }
    best = f;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        read(a[i]);
    for (int i = 1; i <= n; ++i)
        for (int j = i; j <= n; ++j)
        {
            point u = a[j] - a[i];
            check(a[i], u.x, u.y, 2);
            for (int k = j + 1; k <= n; ++k)
            {
                point v = a[k] - a[i];
                long long x = norm2(u), y = norm2(v);
                check(a[i], x * v.y - y * u.y, y * u.x - x * v.x, 2 * cross(u, v));
            }
        }
    print(best);
    putchar('\n');
}
