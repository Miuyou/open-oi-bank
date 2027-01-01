#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
    int id;
} p[200005];
int half(point a)
{
    return a.y < 0 || (!a.y && a.x < 0);
}
bool cmp(point a, point b)
{
    if (half(a) != half(b))
        return half(a) < half(b);
    long long z = a.x * b.y - a.y * b.x;
    return z ? z > 0 : a.id < b.id;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        scanf("%lld%lld", &p[i].x, &p[i].y);
        p[i].id = i + 1;
    }
    sort(p, p + n, cmp);
    long long u = 0, v = 0;
    pair<int, int> ans;
    for (int i = 0; i < n; ++i)
    {
        point a = p[i], b = p[(i + 1) % n];
        long long x = a.x * b.x + a.y * b.y, y = abs(a.x * b.y - a.y * b.x);
        pair<int, int> cur = minmax(a.id, b.id);
        __int128 z = (__int128)x * v - (__int128)y * u;
        if (!i || z > 0 || (!z && x > 0 && u < 0))
            u = x, v = y, ans = cur;
        else if (!z && (x < 0) == (u < 0))
            ans = min(ans, cur);
    }
    cout << ans.first << " " << ans.second;
}
