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
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
point a[200005];
int cnt[200005];
int main()
{
    int n, m = 0, k = 2;
    long long ans = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        point p;
        read(p);
        if (!m || !same(a[m], p))
            a[++m] = p;
        ++cnt[m];
    }
    for (int i = 2; i < m; ++i)
        if (cross(a[i - 1], a[i], a[i + 1]) || dot(a[i], a[i - 1], a[i + 1]) >= 0)
        {
            ++k;
            ans = ans * cnt[i] % 1000000007;
        }
    cout << k << ' ' << ans << '\n';
}
