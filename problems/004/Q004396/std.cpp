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
int main()
{
    int n;
    point p, q;
    cin >> n;
    read(p);
    read(q);
    frac l = {0, 1}, r = {1, 1};
    bool ok = true;
    while (n--)
    {
        long long a, b, c;
        scanf("%lld%lld%lld", &a, &b, &c);
        long long d = a * (q.x - p.x) + b * (q.y - p.y), h = c - a * p.x - b * p.y;
        if (d > 0)
            r = min(r, frac{h, d});
        else if (d < 0)
            l = max(l, frac{-h, -d});
        else if (h < 0)
            ok = false;
    }
    if (!ok || r < l)
        cout << "EMPTY";
    else
    {
        print(l);
        putchar(' ');
        print(r);
    }
}
