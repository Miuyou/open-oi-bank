#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const long long inf = 1LL << 60;
struct edge
{
    int x, c, w;
};
vector<edge> in[N], out[N];
long long f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        fill(f[i] + 1, f[i] + n + 1, -inf);
        f[i][i] = 0;
    }
    while (m--)
    {
        int x, y, c, w;
        cin >> x >> y >> c >> w;
        in[y].push_back({x, c, w});
        out[x].push_back({y, c, w});
        f[x][y] = max(f[x][y], 1LL * w);
    }
    for (int d = 0; d < n; ++d)
    {
        for (int x = 1; x + d <= n; ++x)
        {
            int y = x + d;
            if (f[x][y] == -inf)
                continue;
            for (auto a : in[x])
            {
                for (auto b : out[y])
                    if (a.c == b.c)
                    {
                        f[a.x][b.x] = max(f[a.x][b.x], f[x][y] + a.w + b.w);
                    }
            }
        }
    }
    if (f[1][n] == -inf)
        cout << "NONE";
    else
        cout << f[1][n];
}
