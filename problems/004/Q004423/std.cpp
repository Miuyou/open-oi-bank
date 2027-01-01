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
point a[200005], b[200005];
int n, m;
long long ans, cnt;
void solve(int s)
{
    int j = 0;
    for (int i = 0; i < n; ++i)
    {
        point p = a[i];
        if (!i)
        {
            for (int k = 1; k < m; ++k)
                if (s * cross(p, b[k]) > s * cross(p, b[j]))
                    j = k;
        }
        while (s * cross(p, b[(j + 1) % m]) >= s * cross(p, b[j]))
            j = (j + 1) % m;
        long long d = s * cross(p, b[j]);
        if (d > ans)
            ans = d, cnt = 0;
        if (d == ans)
            cnt += 1 + (cross(p, b[(j + m - 1) % m]) == cross(p, b[j]));
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    for (int i = 0; i < m; ++i)
        read(b[i]);
    if (cross(a[0], a[1], a[2]) < 0)
        reverse(a, a + n);
    if (cross(b[0], b[1], b[2]) < 0)
        reverse(b, b + m);
    solve(1);
    solve(-1);
    cout << ans << ' ' << cnt;
}
