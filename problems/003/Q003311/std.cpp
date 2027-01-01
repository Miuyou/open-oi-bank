#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int a[N], d[N], que[N];
long long f[N];
int main()
{
    int n, m, l = 0, r = 0, cnt = 0;
    long long ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%d", &f[i], &a[i]);
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        long long t = f[x] + a[x];
        if (t > ans)
            ans = t, cnt = 1;
        else if (t == ans)
            cnt++;
        for (auto e : v[x])
        {
            int y = e.y;
            f[y] = max(f[y], t + e.w);
            if (!--d[y])
                que[r++] = y;
        }
    }
    cout << ans << " " << cnt;
}
