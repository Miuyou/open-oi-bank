#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long INF = 1LL << 60;
vector<int> v[N];
long long f[N][2][2];
int w[N];
void dfs(int x, int fa)
{
    f[x][0][1] = f[x][1][1] = INF;
    f[x][1][0] = w[x];
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        for (int a = 0; a < 2; ++a)
        {
            long long off = f[y][0][1], on = f[y][1][1];
            if (a)
            {
                off = min(off, f[y][0][0]);
                on = min(on, f[y][1][0]);
            }
            f[x][a][1] = min(INF, min(f[x][a][1] + min(off, on), f[x][a][0] + on));
            f[x][a][0] = min(INF, f[x][a][0] + off);
        }
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    long long ans = min(f[1][0][1], f[1][1][1]);
    cout << (ans == INF ? -1 : ans);
}
