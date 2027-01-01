#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, mod = 1000000007;
vector<int> v[N];
int id[N], c[N], vis[N], b[N], p[N], cnt;
bool ok = 1;
void dfs(int x)
{
    id[x] = cnt;
    for (auto y : v[x])
    {
        if (!id[y])
        {
            c[y] = c[x] ^ 1;
            dfs(y);
        }
        else if (c[y] == c[x])
            ok = 0;
    }
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[i])
            continue;
        cnt++;
        dfs(i);
    }
    p[0] = 1;
    for (int i = 1; i <= cnt + 1; ++i)
        p[i] = 2 * p[i - 1] % mod;
    for (int i = 1; i <= q; ++i)
    {
        int k, t = cnt + 1;
        bool flag = ok;
        scanf("%d", &k);
        while (k--)
        {
            int x;
            scanf("%d", &x);
            int y = id[x];
            if (vis[y] != i)
            {
                vis[y] = i;
                b[y] = c[x];
                t--;
            }
            else if (b[y] != c[x])
                flag = 0;
        }
        printf("%d\n", flag ? p[t] : 0);
    }
}
