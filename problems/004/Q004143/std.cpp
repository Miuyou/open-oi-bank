#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long INF = 1LL << 60;
vector<int> v[N];
long long f[N][2][2];
int w[N], b[N];
void dfs(int x, int fa)
{
    for (int y : v[x])
    {
        if (y != fa)
            dfs(y, x);
    }
    for (int a = 0; a <= 1; ++a)
    {
        f[x][a][0] = f[x][a][1] = INF;
        if (a && w[x] < 0)
            continue;
        long long cost = a * w[x];
        int cnt = 0;
        vector<long long> d;
        bool ok = true;
        for (int y : v[x])
        {
            if (y == fa)
                continue;
            long long off = f[y][0][a], on = f[y][1][a];
            if (off == INF && on == INF)
            {
                ok = false;
                break;
            }
            if (on <= off)
            {
                cost += on;
                ++cnt;
            }
            else
            {
                cost += off;
                if (on < INF)
                    d.push_back(on - off);
            }
        }
        if (!ok)
            continue;
        sort(d.begin(), d.end());
        for (int p = 0; p < 2; ++p)
        {
            int need = max(0, b[x] - a - p - cnt);
            if (need <= (int)d.size())
                f[x][a][p] = accumulate(d.begin(), d.begin() + need, cost);
        }
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    long long ans = min(f[1][0][0], f[1][1][0]);
    cout << (ans == INF ? -1 : ans);
}
