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
bool cut(point a, point b, point c, point d)
{
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 && sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}
bool hit(point a, point b, point c, point d)
{
    if (on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b))
        return true;
    return cut(a, b, c, d);
}
point a[2005], b[2005];
int q[2005];
bool vis[2005];
int main()
{
    int n, cnt = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        read(a[i]), read(b[i]);
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        ++cnt;
        int l = 0, r = 1;
        vis[i] = true;
        q[0] = i;
        while (l < r)
        {
            int u = q[l++];
            for (int v = 1; v <= n; ++v)
            {
                if (vis[v] || !hit(a[u], b[u], a[v], b[v]))
                    continue;
                vis[v] = true;
                q[r++] = v;
            }
        }
        ans = max(ans, r);
    }
    cout << cnt << " " << ans;
}
