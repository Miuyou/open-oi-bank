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
long long sq(long long x)
{
    return x * x;
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point a[270005], b[270005], c[270005];
long long best = LLONG_MAX;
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
            if (c[i].id != c[j].id)
                best = min(best, dis(c[i], c[j]));
}
int main()
{
    int n, k = 0;
    long long w, h;
    cin >> n >> w >> h;
    for (int i = 1; i <= n; ++i)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        for (int j = -1; j <= 1; ++j)
            for (int t = -1; t <= 1; ++t)
                a[++k] = {x + j * w, y + t * h, i};
    }
    sort(a + 1, a + k + 1);
    solve(1, k);
    cout << best << '\n';
}
