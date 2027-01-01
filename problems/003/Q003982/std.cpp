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
int main()
{
    int n;
    cin >> n;
    vector<point> p(n);
    for (point &v : p)
        read(v);
    auto a = hull(p);
    int m = a.size();
    map<point, long double> ans;
    if (m <= 2)
    {
        for (point v : a)
            ans[v] = 1.0L / m;
    }
    else
    {
        for (int i = 0; i < m; ++i)
        {
            point u = a[(i + m - 1) % m], v = a[i], w = a[(i + 1) % m];
            point x = {v.x - u.x, v.y - u.y}, y = {w.x - v.x, w.y - v.y};
            long long d = x.x * y.x + x.y * y.y;
            ans[v] = atan2l(cross(x, y), d) / (2 * acosl(-1.0L));
        }
    }
    for (point v : p)
        printf("%.12Lf\n", ans[v]);
}
