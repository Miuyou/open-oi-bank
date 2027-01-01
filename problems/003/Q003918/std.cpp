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
bool block(point s, point t, point a, point b)
{
    int x = sgn(cross(s, t, a)), y = sgn(cross(s, t, b));
    if (!x && !y)
    {
        if (s.x != t.x)
            return max(a.x, b.x) > min(s.x, t.x) && min(a.x, b.x) < max(s.x, t.x);
        return max(a.y, b.y) > min(s.y, t.y) && min(a.y, b.y) < max(s.y, t.y);
    }
    return x * y <= 0 && sgn(cross(a, b, s)) * sgn(cross(a, b, t)) < 0;
}
point a[2005], b[2005];
int main()
{
    int n, q, ans = 0;
    cin >> n >> q;
    point s;
    read(s);
    for (int i = 1; i <= n; ++i)
        read(a[i]), read(b[i]);
    while (q--)
    {
        point t;
        read(t);
        bool ok = true;
        for (int i = 1; i <= n; ++i)
        {
            if (block(s, t, a[i], b[i]))
            {
                ok = false;
                break;
            }
        }
        if (ok)
            ++ans;
    }
    cout << ans;
}
