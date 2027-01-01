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
point a[200005], b[200005], c[200005];
long long best = LLONG_MAX, cnt = 0;
void solve(int l, int r)
{
    if (l == r)
        return;
    int m = (l + r) / 2;
    long long x = a[m].x;
    solve(l, m);
    solve(m + 1, r);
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
            if (d < best)
                best = d, cnt = 1;
            else if (d == best)
                ++cnt;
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
    for (int i = 1, j; i <= n; i = j)
    {
        j = i + 1;
        while (j <= n && same(a[i], a[j]))
            ++j;
        cnt += 1LL * (j - i) * (j - i - 1) / 2;
    }
    if (cnt)
        best = 0;
    else
    {
        for (int i = 1; i <= n; ++i)
            a[i].id = i;
        solve(1, n);
    }
    cout << best << ' ' << cnt << '\n';
}
