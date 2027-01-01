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
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
bool operator==(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
vector<point> hull(vector<point> a)
{
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    if (a.size() <= 1)
        return a;
    vector<point> b;
    for (int k = 0; k < 2; ++k)
    {
        int s = b.size();
        for (point p : a)
        {
            int t = b.size();
            while (t >= s + 2 && cross(b[t - 2], b[t - 1], p) <= 0)
            {
                b.pop_back();
                --t;
            }
            b.push_back(p);
        }
        b.pop_back();
        reverse(a.begin(), a.end());
    }
    return b;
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
struct face
{
    point v;
    int id;
};
bool cmpface(face a, face b)
{
    return cmp(a.v, b.v);
}
vector<face> normals(const vector<point> &a)
{
    int n = a.size();
    vector<face> b;
    for (int i = 0; i < n; ++i)
    {
        point x = a[i], y = a[(i + 1) % n];
        b.push_back({{y.y - x.y, x.x - y.x}, i});
    }
    rotate(b.begin(), min_element(b.begin(), b.end(), cmpface), b.end());
    return b;
}
int findface(const vector<face> &b, point v)
{
    auto it = lower_bound(b.begin(), b.end(), face{v, 0}, cmpface);
    if (it == b.end())
        it = b.begin();
    return it->id;
}
long long value(point a, point b)
{
    return a.x * b.x + a.y * b.y;
}
int main()
{
    int n, q;
    cin >> n >> q;
    vector<point> a(n);
    for (point &p : a)
        read(p);
    auto b = hull(a);
    vector<face> f;
    if (b.size() > 2)
        f = normals(b);
    while (q--)
    {
        point p;
        read(p);
        long long d;
        if (b.size() <= 2)
            d = max(value(b[0], p), value(b.back(), p));
        else
            d = value(b[findface(f, p)], p);
        if (d <= 0)
            puts("INF");
        else
            printf("1/%lld\n", d);
    }
}
