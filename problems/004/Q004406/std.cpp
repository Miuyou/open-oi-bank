#include <bits/stdc++.h>
using namespace std;
struct wall
{
    long long a, b, c;
};
struct hpoint
{
    long long x, y, d;
};
long long side(wall w, hpoint p)
{
    return w.a * p.x + w.b * p.y - w.c * p.d;
}
using i128 = __int128;
i128 gcd128(i128 a, i128 b)
{
    return b ? gcd128(b, a % b) : a;
}
hpoint joint(hpoint p, hpoint q, i128 u, i128 v)
{
    i128 x = v * p.x - u * q.x, y = v * p.y - u * q.y, d = v * p.d - u * q.d;
    if (d < 0)
        x = -x, y = -y, d = -d;
    i128 g = gcd128(gcd128(x < 0 ? -x : x, y < 0 ? -y : y), d);
    return {(long long)(x / g), (long long)(y / g), (long long)(d / g)};
}
void clip(vector<hpoint> &p, wall w)
{
    if (p.empty())
        return;
    vector<hpoint> t;
    hpoint a = p.back();
    long long u = side(w, a);
    for (hpoint b : p)
    {
        long long v = side(w, b);
        if ((u < 0 && v > 0) || (u > 0 && v < 0))
            t.push_back(joint(a, b, u, v));
        if (v <= 0)
            t.push_back(b);
        a = b;
        u = v;
    }
    p.swap(t);
}
long double area(const vector<hpoint> &p)
{
    if (p.size() < 3)
        return 0;
    long double s = 0;
    hpoint a = p[0];
    for (int i = 2; i < (int)p.size(); ++i)
    {
        hpoint b = p[i - 1], c = p[i];
        i128 x = (i128)a.x * ((i128)b.y * c.d - (i128)b.d * c.y);
        i128 y = (i128)a.y * ((i128)b.d * c.x - (i128)b.x * c.d);
        i128 z = (i128)a.d * ((i128)b.x * c.y - (i128)b.y * c.x);
        s += (long double)(x + y + z) / a.d / b.d / c.d;
    }
    return fabsl(s) / 2;
}
int main()
{
    int n;
    long long l;
    cin >> l >> n;
    vector<hpoint> p = {{-l, -l, 1}, {l, -l, 1}, {l, l, 1}, {-l, l, 1}};
    while (n--)
    {
        wall w;
        scanf("%lld%lld%lld", &w.a, &w.b, &w.c);
        clip(p, w);
        printf("%.12Lf\n", area(p));
    }
}
