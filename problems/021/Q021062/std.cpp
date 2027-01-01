#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
    bool operator<(point b) const
    {
        if (x != b.x)
            return x < b.x;
        return y < b.y;
    }
};
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
vector<point> build(vector<point> a)
{
    sort(a.begin(), a.end());
    vector<point> v;
    for (point p : a)
    {
        if (!v.empty() && v.back().x == p.x)
            continue;
        int h = v.size();
        while (h >= 2 && cross(v[h - 2], v[h - 1], p) <= 0)
        {
            v.pop_back();
            --h;
        }
        v.push_back(p);
    }
    return v;
}
long long get(const vector<point> &v, long long x)
{
    auto i = lower_bound(v.begin(), v.end(), x, [](point p, long long t)
                         { return p.x < t; });
    if (i->x == x)
        return i->y;
    point a = *prev(i), b = *i;
    long long p = (b.x - x) * a.y + (x - a.x) * b.y, d = b.x - a.x;
    return p / d + (p % d > 0);
}
int main()
{
    int n, q;
    cin >> n >> q;
    vector<point> a(n);
    for (point &p : a)
        cin >> p.x >> p.y;
    auto low = build(a);
    for (point &p : a)
        p.y = -p.y;
    auto high = build(a);
    while (q--)
    {
        long long x;
        cin >> x;
        if (x < low.front().x || x > low.back().x)
            cout << "0\n";
        else
            cout << max(0LL, 1 - get(low, x) - get(high, x)) << "\n";
    }
}
