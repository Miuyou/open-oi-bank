#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N], d[N], vis[N], que[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= q; ++i)
    {
        int s, k;
        scanf("%d%d", &s, &k);
        int l = 0, r = 1;
        que[0] = s;
        d[s] = 0;
        vis[s] = i;
        long long ans = 0;
        while (l < r)
        {
            int x = que[l++];
            ans += a[x];
            if (d[x] == k)
                continue;
            for (auto y : v[x])
            {
                if (vis[y] == i)
                    continue;
                vis[y] = i;
                d[y] = d[x] + 1;
                que[r++] = y;
            }
        }
        printf("%lld\n", ans);
    }
}
