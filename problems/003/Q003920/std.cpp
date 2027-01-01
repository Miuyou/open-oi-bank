#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
bool same(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
point a[405];
int w[205];
int main()
{
    int n;
    cin >> n;
    long long sum = 0, ans = -1;
    for (int i = 0; i < n; ++i)
    {
        point &p = a[2 * i], &q = a[2 * i + 1];
        cin >> p.x >> p.y >> q.x >> q.y >> w[i];
        sum += w[i];
    }
    for (int i = 0; i < 2 * n; ++i)
    {
        for (int j = 0; j < i; ++j)
        {
            if (same(a[i], a[j]))
                continue;
            long long now = 0;
            for (int k = 0; k < n; ++k)
            {
                int u = sgn(cross(a[i], a[j], a[2 * k]));
                int v = sgn(cross(a[i], a[j], a[2 * k + 1]));
                if (u * v <= 0)
                    now += w[k];
            }
            ans = max(ans, now);
        }
    }
    cout << (ans < 0 ? sum : ans);
}
