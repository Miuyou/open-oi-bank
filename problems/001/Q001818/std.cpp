#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int c[N], w[N], que[N];
long long b[N];
bool vis[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &c[i], &w[i]);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        int l = 0, r = 1;
        que[0] = i;
        vis[i] = 1;
        long long mx = 0;
        while (l < r)
        {
            int x = que[l++];
            ans += w[x];
            b[c[x]] += w[x];
            mx = max(mx, b[c[x]]);
            for (auto y : v[x])
            {
                if (vis[y])
                    continue;
                vis[y] = 1;
                que[r++] = y;
            }
        }
        ans -= mx;
        for (int j = 0; j < r; ++j)
            b[c[que[j]]] = 0;
    }
    cout << ans;
}
