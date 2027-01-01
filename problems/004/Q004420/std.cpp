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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
point p[400005];
__int128 s[400005];
__int128 area(int i, int j)
{
    return s[j] - s[i] + cross(p[j], p[i]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    if (cross(p[0], p[1], p[2]) < 0)
        reverse(p, p + n);
    for (int i = 0; i < n; ++i)
        p[i + n] = p[i];
    for (int i = 1; i < 2 * n; ++i)
        s[i] = s[i - 1] + cross(p[i - 1], p[i]);
    __int128 all = s[n];
    long long ans = LLONG_MAX;
    int cnt = 0;
    for (int i = 0, j = 2; i < n; ++i)
    {
        j = max(j, i + 2);
        while (j <= i + n - 2 && 2 * area(i, j) < all)
            ++j;
        for (int k = j - 1; k <= j; ++k)
        {
            if (k < i + 2 || k > i + n - 2)
                continue;
            long long d = abs((long long)(2 * area(i, k) - all));
            if (d < ans)
                ans = d, cnt = 0;
            if (d == ans)
                ++cnt;
        }
    }
    cout << ans << ' ' << cnt / 2;
}
