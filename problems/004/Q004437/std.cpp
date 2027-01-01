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
point get()
{
    point a, b;
    read(a);
    read(b);
    return {a.x - b.x, a.y - b.y};
}
int main()
{
    int n;
    cin >> n;
    point a = get(), o = {0, 0};
    frac ans = {LLONG_MAX, 1}, t = {0, 1};
    for (int i = 0; i < n; ++i)
    {
        point b = get();
        long long p = a.x * (a.x - b.x) + a.y * (a.y - b.y), d = dis(a, b);
        frac v, u;
        if (p <= 0)
        {
            v = {dis(o, a), 1};
            u = {i, 1};
        }
        else if (p >= d)
        {
            v = {dis(o, b), 1};
            u = {i + 1, 1};
        }
        else
        {
            long long h = cross(a, b);
            v = {h * h, d};
            u = {i * d + p, d};
        }
        if (v < ans)
        {
            ans = v;
            t = u;
        }
        a = b;
    }
    print(t);
    putchar(' ');
    print(ans);
    putchar('\n');
}
