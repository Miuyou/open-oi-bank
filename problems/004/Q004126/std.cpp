#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, mod = 1000000007;
const long long NEG = -(1LL << 60);
struct State
{
    long long val = NEG, ways = 0;
    void update(long long v, long long c)
    {
        if (v > val)
        {
            val = v;
            ways = c;
        }
        else if (v == val)
            ways = (ways + c) % mod;
    }
};
State f[N][2][2];
int w[N];
vector<int> v[N];
void dfs(int x, int fa)
{
    f[x][0][0] = {0, 1};
    f[x][1][0] = {w[x], 1};
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        for (int a = 0; a <= 1; ++a)
        {
            State g[2];
            for (int b = 0; b <= 1; ++b)
            {
                State u = f[x][a][b];
                if (u.val == NEG)
                    continue;
                for (int c = 0; c <= 1; ++c)
                {
                    for (int d = 0; d <= 1; ++d)
                    {
                        int z = b + d + a * c;
                        State t = f[y][c][d];
                        if (z > 1 || t.val == NEG)
                            continue;
                        g[z].update(u.val + t.val, u.ways * t.ways % mod);
                    }
                }
            }
            f[x][a][0] = g[0];
            f[x][a][1] = g[1];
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
    State ans = f[1][0][1];
    ans.update(f[1][1][1].val, f[1][1][1].ways);
    cout << ans.val << " " << ans.ways;
}
