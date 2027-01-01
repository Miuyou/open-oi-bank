#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y, w;
};
int half(point a)
{
    return a.y < 0 || (!a.y && a.x < 0);
}
bool cmp(point a, point b)
{
    if (half(a) != half(b))
        return half(a) < half(b);
    return a.x * b.y > a.y * b.x;
}
long long cross(point u, point v)
{
    return u.x * v.y - u.y * v.x;
}
point p[200005], a[400005];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 0; i < n; ++i)
        scanf("%lld%lld%lld", &p[i].x, &p[i].y, &p[i].w);
    sort(p, p + n, cmp);
    for (int i = 0; i < n; ++i)
    {
        if (m && half(a[m - 1]) == half(p[i]) && !cross(a[m - 1], p[i]))
            a[m - 1].w += p[i].w;
        else
            a[m++] = p[i];
    }
    for (int i = 0; i < m; ++i)
        a[m + i] = a[i];
    long long sum = 0, ans = 0;
    for (int i = 0, j = 0; i < m; ++i)
    {
        while (j < i + m && cross(a[i], a[j]) >= 0)
            sum += a[j++].w;
        ans = max(ans, sum);
        sum -= a[i].w;
    }
    cout << ans;
}
