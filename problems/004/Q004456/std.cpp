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
point a[100005], b[100005], c[100005];
int k;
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
    int t = 0;
    for (int i = l; i <= r; ++i)
        if (sq(a[i].x - x) < best)
            c[++t] = a[i];
    for (int i = 1; i <= t; ++i)
        for (int j = i + 1; j <= t && sq(c[j].y - c[i].y) < best; ++j)
            if (abs(c[i].id - c[j].id) > k)
                best = min(best, dis(c[i], c[j]));
}
int main()
{
    int n;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &a[i].x, &a[i].y);
        a[i].id = i;
    }
    sort(a + 1, a + n + 1);
    solve(1, n);
    cout << best << '\n';
}
