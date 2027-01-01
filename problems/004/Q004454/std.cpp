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
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
long long sq(long long x)
{
    return x * x;
}
point p[200005], a[200005], b[200005], c[200005];
int n, u, v;
long long best;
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
        if (sq(a[i].x - x) < best)
            c[++k] = a[i];
    for (int i = 1; i <= k; ++i)
        for (int j = i + 1; j <= k && sq(c[j].y - c[i].y) < best; ++j)
        {
            long long d = dis(c[i], c[j]);
            if (d < best)
                best = d, u = c[i].id, v = c[j].id;
        }
}
long long run(int ban)
{
    best = LLONG_MAX;
    int k = 0;
    for (int i = 1; i <= n; ++i)
        if (p[i].id != ban)
            a[++k] = p[i];
    solve(1, k);
    return best;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &p[i].x, &p[i].y);
        p[i].id = i;
    }
    sort(p + 1, p + n + 1);
    long long ans = run(0);
    int s = u, t = v, id = 1;
    for (int i : {s, t})
    {
        long long d = run(i);
        if (d > ans || (d == ans && i < id))
            ans = d, id = i;
    }
    cout << ans << ' ' << id << '\n';
}
