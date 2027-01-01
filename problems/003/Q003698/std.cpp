#include <bits/stdc++.h>
using namespace std;
const int N = 1200 + 10;
vector<int> v[N];
bool vis[N][N];
int a[N];
int code(int x)
{
    return 2 * abs(x) + (x > 0);
}
void dfs(int s, int x)
{
    vis[s][x] = true;
    for (int y : v[x])
    {
        if (!vis[s][y])
            dfs(s, y);
    }
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[code(x)].push_back(code(-y));
        v[code(y)].push_back(code(-x));
    }
    for (int i = 2; i <= 2 * n + 1; ++i)
        dfs(i, i);
    while (q--)
    {
        int k;
        scanf("%d", &k);
        for (int i = 1; i <= k; ++i)
        {
            int x;
            scanf("%d", &x);
            a[i] = code(x);
        }
        bool ok = true;
        for (int i = 1; i <= k; ++i)
        {
            for (int j = 1; j <= k; ++j)
            {
                if (vis[a[i]][a[j] ^ 1])
                    ok = false;
            }
        }
        putchar(ok ? '1' : '0');
    }
}
