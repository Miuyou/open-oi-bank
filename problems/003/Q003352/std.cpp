#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long f[N][N];
int k;
void dfs(int x, int fa)
{
    fill(f[x] + 2, f[x] + k + 1, -inf);
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == fa)
            continue;
        dfs(y, x);
        for (int j = k; j >= 1; --j)
        {
            for (int b = 1; b <= j; ++b)
            {
                if (f[x][j - b] == -inf || f[y][b] == -inf)
                    continue;
                long long w = 1LL * e.w * b * (k - b);
                f[x][j] = max(f[x][j], f[x][j - b] + f[y][b] + w);
            }
        }
    }
}
int main()
{
    int n;
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    cout << f[1][k];
}
