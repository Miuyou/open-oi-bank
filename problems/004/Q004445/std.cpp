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
point a[100005], b[100005];
long long solve(int l, int r)
{
    if (l == r)
        return LLONG_MAX;
    int m = (l + r) / 2;
    long long d = min(solve(l, m), solve(m + 1, r));
    if (!d)
        return 0;
    int k = 0;
    for (int i = l; i <= r; ++i)
        if (sq(a[i].x - a[m].x) < d)
            b[++k] = a[i];
    sort(b + 1, b + k + 1, cmpy);
    for (int i = 1; i <= k; ++i)
        for (int j = i + 1; j <= k && sq(b[j].y - b[i].y) < d; ++j)
            d = min(d, dis(b[i], b[j]));
    return d;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        read(a[i]);
    cout << solve(1, n) << '\n';
}
