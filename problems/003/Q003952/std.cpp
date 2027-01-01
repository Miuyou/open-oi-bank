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
int n, q;
point t[1505];
void solve(point p)
{
    int ans = 0;
    for (int i = 0; i < n; ++i)
    {
        point a = t[i], b = t[(i + 1) % n];
        if (on(a, b, p))
        {
            puts("ON");
            return;
        }
        long long d = cross(a, b, p);
        if (a.y <= p.y && p.y < b.y && d > 0)
            ++ans;
        if (b.y <= p.y && p.y < a.y && d < 0)
            --ans;
    }
    printf("%d\n", ans);
}
int main()
{
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        read(t[i]);
    while (q--)
    {
        point p;
        read(p);
        solve(p);
    }
}
