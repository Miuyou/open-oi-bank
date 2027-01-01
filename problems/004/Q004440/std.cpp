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
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
point a[265];
int w[265];
int main()
{
    int n, m = 0, ans = 0, cnt = 0;
    map<point, int> pos;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        point p;
        read(p);
        ++pos[p];
    }
    for (auto [p, c] : pos)
    {
        a[++m] = p;
        w[m] = c;
    }
    for (int i = 1; i <= m; ++i)
        for (int j = i + 1; j <= m; ++j)
        {
            map<pair<long long, long long>, int> sum;
            for (int k = j + 1; k <= m; ++k)
            {
                long long x = dot(a[k], a[i], a[j]), y = cross(a[i], a[j], a[k]);
                if (!y)
                    continue;
                if (y < 0)
                    x = -x, y = -y;
                long long g = gcd(abs(x), y);
                sum[{x / g, y / g}] += w[k];
            }
            for (auto t : sum)
            {
                int s = w[i] + w[j] + t.second;
                if (s > ans)
                    ans = s, cnt = 1;
                else if (s == ans)
                    ++cnt;
            }
        }
    if (!cnt)
    {
        sort(w + 1, w + m + 1, greater<int>());
        ans = w[1] + w[2];
        cnt = -1;
    }
    cout << ans << ' ' << cnt << '\n';
}
