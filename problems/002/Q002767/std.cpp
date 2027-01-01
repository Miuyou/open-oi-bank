#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
const int P = 1000000007;
vector<int> v[N];
int c[N], cnt[2], f[N], g[N];
bool dfs(int x, int t)
{
    c[x] = t;
    cnt[t]++;
    for (int y : v[x])
    {
        if (c[y] == t)
            return false;
        if (c[y] < 0 && !dfs(y, t ^ 1))
            return false;
    }
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    fill(c + 1, c + n + 1, -1);
    fill(f + 1, f + n + 1, -1);
    f[0] = 1;
    int total = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (c[i] >= 0)
            continue;
        cnt[0] = cnt[1] = 0;
        if (!dfs(i, 0))
        {
            puts("-1 0");
            return 0;
        }
        fill(g, g + n + 1, -1);
        for (int j = 0; j <= total; ++j)
        {
            if (f[j] < 0)
                continue;
            for (int x : cnt)
            {
                int k = j + x;
                g[k] = (max(g[k], 0) + f[j]) % P;
            }
        }
        total += cnt[0] + cnt[1];
        copy(g, g + total + 1, f);
    }
    int k = n / 2;
    while (f[k] < 0)
        k--;
    if (2 * k == n)
        f[k] = 1LL * f[k] * ((P + 1) / 2) % P;
    cout << k * (n - k) - m << " " << f[k];
}
