#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
struct edge
{
    int y, c;
};
vector<edge> v[N];
int n, m, a[N], row[N], side[N], cnt[N], col[N];
bool build()
{
    for (int j = 1; j * 2 <= m + 1; ++j)
    {
        int k = m + 1 - j;
        fill(cnt + 1, cnt + n + 1, 0);
        for (int i = 1; i <= n; ++i)
        {
            for (int b = 0; b <= (j != k); ++b)
            {
                int x = a[(i - 1) * m + (b ? k : j)];
                cnt[x]++;
                if (cnt[x] == 1)
                {
                    row[x] = i;
                    side[x] = b;
                }
                else if (cnt[x] == 2)
                {
                    int y = row[x], w = 1 ^ b ^ side[x];
                    v[i].push_back({y, w});
                    v[y].push_back({i, w});
                }
            }
        }
        for (int x = 1; x <= n; ++x)
        {
            if (cnt[x] != (j == k ? 1 : 2))
                return false;
        }
    }
    return true;
}
bool dfs(int x, int c)
{
    col[x] = c;
    for (auto e : v[x])
    {
        int y = e.y, t = c ^ e.c;
        if (col[y] == -1)
        {
            if (!dfs(y, t))
                return false;
        }
        else if (col[y] != t)
            return false;
    }
    return true;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n * m; ++i)
        scanf("%d", &a[i]);
    if (!build())
    {
        cout << 0;
        return 0;
    }
    fill(col + 1, col + n + 1, -1);
    int ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (col[i] != -1)
            continue;
        if (!dfs(i, 0))
        {
            cout << 0;
            return 0;
        }
        ans = ans * 2 % mod;
    }
    cout << ans;
}
