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
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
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
point p[80005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    long long s = 0;
    for (int i = 0; i < n; ++i)
        s += cross(p[i], p[(i + 1) % n]);
    if (s < 0)
        reverse(p, p + n);
    frac ans = {1000000000000000000LL, 1};
    for (int i = 0, j = 1; i < n; ++i)
    {
        point a = p[i], b = p[(i + 1) % n];
        while (cross(a, b, p[(j + 1) % n]) >= cross(a, b, p[j]))
            j = (j + 1) % n;
        long long h = cross(a, b, p[j]);
        ans = min(ans, frac{h * h, dis(a, b)});
    }
    print(ans);
}
