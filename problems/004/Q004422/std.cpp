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
point operator+(point a, point b)
{
    return {a.x + b.x, a.y + b.y};
}
point operator-(point a, point b)
{
    return {a.x - b.x, a.y - b.y};
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
int half(point a)
{
    return a.y < 0 || (!a.y && a.x < 0);
}
bool cmp(point a, point b)
{
    if (half(a) != half(b))
        return half(a) < half(b);
    return a.x * b.y > a.y * b.x;
}
bool low(point a, point b)
{
    if (a.y != b.y)
        return a.y < b.y;
    return a.x < b.x;
}
void prepare(vector<point> &a)
{
    if (cross(a[0], a[1], a[2]) < 0)
        reverse(a.begin(), a.end());
    rotate(a.begin(), min_element(a.begin(), a.end(), low), a.end());
    a.push_back(a[0]);
}
vector<point> mergepoly(vector<point> &a, vector<point> &b)
{
    prepare(a);
    prepare(b);
    int n = a.size() - 1, m = b.size() - 1, i = 0, j = 0;
    vector<point> c;
    while (i < n || j < m)
    {
        c.push_back(a[i] + b[j]);
        if (i == n)
            ++j;
        else if (j == m)
            ++i;
        else
        {
            point x = a[i + 1] - a[i], y = b[j + 1] - b[j];
            if (cmp(x, y))
                ++i;
            else if (cmp(y, x))
                ++j;
            else
                ++i, ++j;
        }
    }
    return c;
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
int main()
{
    int n, m;
    cin >> n >> m;
    vector<point> a(n), b(m);
    for (point &p : a)
        read(p);
    for (point &p : b)
    {
        read(p);
        p = {-p.x, -p.y};
    }
    auto c = mergepoly(a, b);
    point o = {0, 0}, u = c.back();
    long double l = 1e18L, r = 0;
    bool in = true;
    for (point v : c)
    {
        long long h = cross(u, v, o);
        if (h < 0)
            in = false;
        long double d = sqrtl(dis(o, v));
        r = max(r, d);
        l = min(l, d);
        if (dot(u, v, o) >= 0 && dot(v, u, o) >= 0)
            l = min(l, abs(h) / sqrtl(dis(u, v)));
        u = v;
    }
    printf("%.12Lf %.12Lf", in ? 0.0L : l, r);
}
