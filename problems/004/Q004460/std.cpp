#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
    int id;
};
bool operator<(point a, point b)
{
    return tie(a.x, a.y, a.id) < tie(b.x, b.y, b.id);
}
bool cmpy(point a, point b)
{
    return a.y < b.y;
}
bool same(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
long long sq(long long x)
{
    return x * x;
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point a[100005], b[100005], c[100005];
int f[100005], sz[100005];
long long best = LLONG_MAX;
int findrt(int x)
{
    return f[x] == x ? x : f[x] = findrt(f[x]);
}
void unite(int x, int y)
{
    x = findrt(x);
    y = findrt(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    f[y] = x;
    sz[x] += sz[y];
}
void solve(int l, int r, bool linkedge)
{
    if (l == r)
        return;
    int m = (l + r) / 2;
    long long x = a[m].x;
    solve(l, m, linkedge);
    solve(m + 1, r, linkedge);
    merge(a + l, a + m + 1, a + m + 1, a + r + 1, b + l, cmpy);
    copy(b + l, b + r + 1, a + l);
    int k = 0;
    for (int i = l; i <= r; ++i)
        if (sq(a[i].x - x) <= best)
            c[++k] = a[i];
    for (int i = 1; i <= k; ++i)
        for (int j = i + 1; j <= k && sq(c[j].y - c[i].y) <= best; ++j)
        {
            if ((c[i].id <= m) == (c[j].id <= m))
                continue;
            long long d = dis(c[i], c[j]);
            if (!linkedge)
                best = min(best, d);
            else if (d == best)
                unite(c[i].id, c[j].id);
        }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &a[i].x, &a[i].y);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1);
    int cnt = 0, mx = 0;
    for (int i = 1, j; i <= n; i = j)
    {
        j = i + 1;
        while (j <= n && same(a[i], a[j]))
            ++j;
        ++cnt;
        mx = max(mx, j - i);
    }
    if (mx > 1)
    {
        cout << cnt << ' ' << mx << '\n';
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        a[i].id = f[i] = i;
        sz[i] = 1;
    }
    solve(1, n, false);
    sort(a + 1, a + n + 1);
    solve(1, n, true);
    cnt = mx = 0;
    for (int i = 1; i <= n; ++i)
        if (f[i] == i)
            ++cnt, mx = max(mx, sz[i]);
    cout << cnt << ' ' << mx << '\n';
}
