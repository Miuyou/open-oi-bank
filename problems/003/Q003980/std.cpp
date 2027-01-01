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
long long value(point a, point v)
{
    return a.x * v.x + a.y * v.y;
}
int main()
{
    int n, q;
    cin >> n >> q;
    vector<point> a(n);
    vector<int> id(n);
    for (int i = 0; i < n; ++i)
        read(a[i]), id[i] = i + 1;
    if (cross(a[0], a[1], a[2]) < 0)
    {
        reverse(a.begin(), a.end());
        reverse(id.begin(), id.end());
    }
    auto b = normals(a);
    while (q--)
    {
        point v;
        read(v);
        int i = findface(b, v), j = (i + 1) % n;
        long long x = value(a[i], v), y = value(a[j], v);
        if (y > x || (y == x && id[j] < id[i]))
            swap(i, j);
        printf("%lld %d\n", value(a[i], v), id[i]);
    }
}
