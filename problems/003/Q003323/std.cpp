#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
int f[N], g[N], d[N], que[N], cnt[N], ans[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!d[i])
            que[r++] = i;
        f[i] = g[i] = 1;
    }
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
        {
            f[y] = max(f[y], f[x] + 1);
            if (!--d[y])
                que[r++] = y;
        }
    }
    for (int i = n - 1; i >= 0; --i)
    {
        int x = que[i];
        for (auto y : v[x])
            g[x] = max(g[x], g[y] + 1);
    }
    int len = *max_element(f + 1, f + n + 1);
    for (int i = 1; i <= n; ++i)
        if (f[i] + g[i] - 1 == len)
            cnt[f[i]]++;
    int k = 0;
    for (int i = 1; i <= n; ++i)
        if (f[i] + g[i] - 1 == len && cnt[f[i]] == 1)
            ans[++k] = i;
    cout << k;
    for (int i = 1; i <= k; ++i)
        printf(" %d", ans[i]);
}
