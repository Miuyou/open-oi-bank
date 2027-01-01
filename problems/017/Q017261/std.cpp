#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, l, d;
};
int n, a[N], h;
vector<edge> v[N];
long long f[N];
bool check(long long c)
{
    fill(f + 1, f + n + 1, -1);
    f[1] = min(c, 1LL * a[1]);
    for (int x = 1; x <= n; ++x)
    {
        for (auto e : v[x])
            if (f[x] >= e.l)
            {
                f[e.y] = max(f[e.y], min(c, f[x] - e.d + a[e.y]));
            }
    }
    return f[n] >= h;
}
int main()
{
    int m;
    cin >> n >> m >> h;
    long long l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        r += a[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, t, d;
        cin >> x >> y >> t >> d;
        v[x].push_back({y, t, d});
    }
    if (!check(r))
    {
        cout << -1;
        return 0;
    }
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
