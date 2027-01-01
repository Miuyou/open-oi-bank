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
bool on(point a, point b, point p)
{
    return cross(a, b, p) == 0 && dot(p, a, b) <= 0;
}
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
int locate(const vector<point> &a, point p)
{
    int n = a.size();
    long long l = cross(a[0], a[1], p), r = cross(a[0], a[n - 1], p);
    if (l < 0 || r > 0)
        return -1;
    if (!l)
        return on(a[0], a[1], p) ? 0 : -1;
    if (!r)
        return on(a[0], a[n - 1], p) ? 0 : -1;
    int u = 1, v = n - 1;
    while (v - u > 1)
    {
        int m = (u + v) / 2;
        if (cross(a[0], a[m], p) >= 0)
            u = m;
        else
            v = m;
    }
    return sgn(cross(a[u], a[v], p));
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    vector<point> a(n), b(m);
    for (point &p : a)
        read(p);
    for (point &p : b)
    {
        read(p);
        p = {-p.x, -p.y};
    }
    auto c = mergepoly(a, b);
    while (q--)
    {
        point p;
        read(p);
        int k = locate(c, p);
        puts(k < 0 ? "FREE" : k == 0 ? "TOUCH"
                                     : "OVERLAP");
    }
}
