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
struct wall
{
    long long a, b, c;
};
vector<wall> edges(vector<point> &p)
{
    point u = p.back();
    long long s = 0;
    for (point v : p)
    {
        s += cross(u, v);
        u = v;
    }
    if (s < 0)
        reverse(p.begin(), p.end());
    vector<wall> w;
    u = p.back();
    for (point v : p)
    {
        long long a = v.y - u.y, b = u.x - v.x;
        w.push_back({a, b, a * u.x + b * u.y});
        u = v;
    }
    return w;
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
frac l, r;
bool ok;
void cut(long long d, long long h)
{
    if (d > 0)
        r = min(r, frac{h, d});
    else if (d < 0)
        l = max(l, frac{-h, -d});
    else if (h < 0)
        ok = false;
}
bool project(vector<wall> &w, long long bound)
{
    l = {-bound, 1};
    r = {bound, 1};
    ok = true;
    for (wall x : w)
    {
        if (!x.b)
            cut(x.a, x.c);
        if (x.b < 0)
            for (wall y : w)
                if (y.b > 0)
                    cut(x.a * y.b - y.a * x.b, x.c * y.b - y.c * x.b);
    }
    return ok && !(r < l);
}
int main()
{
    int n;
    cin >> n;
    vector<point> p(n);
    for (point &u : p)
        read(u);
    auto w = edges(p);
    w.push_back({0, 1, 1000});
    w.push_back({0, -1, 1000});
    if (!project(w, 1000))
    {
        cout << "EMPTY";
        return 0;
    }
    frac y = {-1000, 1};
    for (wall t : w)
        if (t.b < 0)
            y = max(y, frac{t.a * l.a - t.c * l.b, -t.b * l.b});
    print(l);
    putchar(' ');
    print(y);
}
