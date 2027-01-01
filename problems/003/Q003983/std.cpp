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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
long long area(vector<point> &a)
{
    __int128 s = 0;
    point u = a.back();
    for (point v : a)
    {
        s += cross(u, v);
        u = v;
    }
    return abs((long long)s);
}
int main()
{
    int n;
    cin >> n;
    vector<point> p(n);
    map<point, int> id;
    for (int i = 0; i < n; ++i)
    {
        read(p[i]);
        id[p[i]] = i + 1;
    }
    auto a = hull(p);
    long long s = area(a), ans = 0;
    int k = 1;
    for (point u : a)
    {
        vector<point> b;
        for (point v : p)
            if (!(u == v))
                b.push_back(v);
        auto c = hull(b);
        long long t = s - area(c);
        if (t > ans || (t == ans && id[u] < k))
            ans = t, k = id[u];
    }
    cout << ans << ' ' << k;
}
