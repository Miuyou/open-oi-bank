#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
long long sq(long long x)
{
    return x * x;
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
bool cmpy(point a, point b)
{
    return a.y < b.y;
}
point a[200005], b[200005], c[200005];
long long solve(int l, int r)
{
    if (l == r)
        return LLONG_MAX;
    int m = (l + r) / 2;
    long long x = a[m].x;
    long long d = min(solve(l, m), solve(m + 1, r));
    merge(a + l, a + m + 1, a + m + 1, a + r + 1, b + l, cmpy);
    copy(b + l, b + r + 1, a + l);
    int k = 0;
    for (int i = l; i <= r; ++i)
        if (sq(a[i].x - x) < d)
            c[++k] = a[i];
    for (int i = 1; i <= k; ++i)
        for (int j = i + 1; j <= k && sq(c[j].y - c[i].y) < d; ++j)
            d = min(d, dis(c[i], c[j]));
    return d;
}
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        a[i] = {i, a[i - 1].y + x - t};
    }
    cout << solve(0, n) << '\n';
}
