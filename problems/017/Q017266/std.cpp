#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
struct edge
{
    int x, y, w;
} e[10010];
long long f[2][1010];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> e[i].x >> e[i].y >> e[i].w;
    fill(f[0] + 1, f[0] + n + 1, inf);
    f[0][1] = 0;
    for (int i = 1; i <= k; ++i)
    {
        int t = i & 1;
        fill(f[t] + 1, f[t] + n + 1, inf);
        long long c = min(i, k + 1 - i);
        for (int j = 1; j <= m; ++j)
        {
            int x = e[j].x, y = e[j].y;
            f[t][y] = min(f[t][y], f[t ^ 1][x] + c * e[j].w);
        }
    }
    long long ans = f[k & 1][n];
    cout << (ans == inf ? -1 : ans);
}
