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
struct hpoint
{
    long long x, y, d;
};
long long side(wall w, hpoint p)
{
    return w.a * p.x + w.b * p.y - w.c * p.d;
}
hpoint meet(wall u, wall v)
{
    long long x = u.c * v.b - u.b * v.c, y = u.a * v.c - u.c * v.a, d = u.a * v.b - u.b * v.a;
    if (d < 0)
        x = -x, y = -y, d = -d;
    return {x, y, d};
}
long long det(wall u, wall v)
{
    return u.a * v.b - u.b * v.a;
}
int half(wall w)
{
    return w.b < 0 || (!w.b && w.a < 0);
}
bool cmp(wall u, wall v)
{
    if (half(u) != half(v))
        return half(u) < half(v);
    if (det(u, v))
        return det(u, v) > 0;
    return u.c * (abs(v.a) + abs(v.b)) < v.c * (abs(u.a) + abs(u.b));
}
bool same(wall u, wall v)
{
    return half(u) == half(v) && det(u, v) == 0;
}
bool drop(wall a, wall b, wall c)
{
    return side(c, meet(a, b)) >= 0;
}
vector<hpoint> intersect(vector<wall> &w)
{
    sort(w.begin(), w.end(), cmp);
    w.erase(unique(w.begin(), w.end(), same), w.end());
    deque<wall> d;
    for (wall x : w)
    {
        int m = d.size();
        while (m > 1 && drop(d[m - 2], d[m - 1], x))
        {
            if (det(d[m - 2], x) <= 0)
                return {};
            d.pop_back();
            --m;
        }
        d.push_back(x);
    }
    while (d.size() >= 3)
    {
        int m = d.size();
        if (drop(d[m - 2], d[m - 1], d[0]))
        {
            if (det(d[m - 2], d[0]) <= 0)
                return {};
            d.pop_back();
        }
        else if (drop(d[m - 1], d[0], d[1]))
        {
            if (det(d[m - 1], d[1]) <= 0)
                return {};
            d.pop_front();
        }
        else
            break;
    }
    vector<hpoint> p;
    if (d.size() >= 3)
    {
        wall u = d.back();
        for (wall v : d)
        {
            p.push_back(meet(u, v));
            u = v;
        }
    }
    return p;
}
using i128 = __int128;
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
    int m;
    cin >> m;
    vector<wall> w = {{1, 0, 700}, {-1, 0, 700}, {0, 1, 700}, {0, -1, 700}};
    while (m--)
    {
        int n;
        scanf("%d", &n);
        vector<point> p(n);
        for (point &v : p)
            read(v);
        for (wall t : edges(p))
            w.push_back(t);
    }
    printf("%.12Lf", area(intersect(w)));
}
