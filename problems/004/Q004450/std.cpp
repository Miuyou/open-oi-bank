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
tuple<long long, int, int> best = {LLONG_MAX, 0, 0};
void check(point p, point q)
{
    if (p.id > q.id)
        swap(p, q);
    best = min(best, make_tuple(dis(p, q), p.id, q.id));
}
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
        if (sq(a[i].x - x) <= get<0>(best))
            c[++k] = a[i];
    for (int i = 1; i <= k; ++i)
        for (int j = i + 1; j <= k && sq(c[j].y - c[i].y) <= get<0>(best); ++j)
            check(c[i], c[j]);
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
        if (j > i + 1)
            check(a[i], a[i + 1]);
    }
    if (get<0>(best))
        solve(1, n);
    cout << get<1>(best) << ' ' << get<2>(best) << '\n';
}
