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
bool same(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
point p[200005];
int n;
bool check(point a, point b)
{
    int u = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!cross(a, b, p[i]))
            continue;
        if (!u)
            u = i;
        else if (!v)
        {
            if (!same(p[u], p[i]))
                v = i;
        }
        else if (cross(p[u], p[v], p[i]))
            return false;
    }
    return true;
}
int main()
{
    cin >> n;
    int u = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        read(p[i]);
        if (same(p[1], p[i]))
            continue;
        if (!u)
            u = i;
        else if (!v && !same(p[u], p[i]))
            v = i;
    }
    bool ok = !v || check(p[1], p[u]) || check(p[1], p[v]) || check(p[u], p[v]);
    cout << (ok ? "Yes" : "No");
}
