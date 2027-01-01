#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const long long inf = 1LL << 60;
long long d[N][N], w[N][N];
int nxt[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            w[i][j] = inf;
            d[i][j] = (i == j ? 0 : inf);
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        long long z;
        scanf("%d%d%lld", &x, &y, &z);
        w[x][y] = min(w[x][y], z);
        d[x][y] = min(d[x][y], z);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        }
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int t = 1; t <= n; ++t)
        {
            if (x == t || d[x][t] == inf)
                continue;
            for (int y = 1; y <= n; ++y)
            {
                if (w[x][y] + d[y][t] == d[x][t])
                {
                    nxt[x][t] = y;
                    break;
                }
            }
        }
    }
    while (q--)
    {
        int x, t;
        scanf("%d%d", &x, &t);
        if (d[x][t] == inf)
        {
            puts("-1");
            continue;
        }
        vector<int> ans;
        while (x != t)
        {
            ans.push_back(x);
            x = nxt[x][t];
        }
        ans.push_back(t);
        printf("%d", (int)ans.size());
        for (int y : ans)
            printf(" %d", y);
        puts("");
    }
}
