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
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
bool on(point a, point b, point p)
{
    return cross(a, b, p) == 0 && dot(p, a, b) <= 0;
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
    int m, q;
    cin >> m >> q;
    vector<vector<point>> a(m + 1);
    for (int i = 1; i <= m; ++i)
    {
        int n;
        scanf("%d", &n);
        a[i].resize(n);
        for (point &p : a[i])
            read(p);
        if (cross(a[i][0], a[i][1], a[i][2]) < 0)
            reverse(a[i].begin(), a[i].end());
    }
    while (q--)
    {
        point p;
        read(p);
        int l = 0, r = m;
        while (l < r)
        {
            int mid = (l + r + 1) / 2;
            if (locate(a[mid], p) >= 0)
                l = mid;
            else
                r = mid - 1;
        }
        printf("%d\n", l);
    }
}
