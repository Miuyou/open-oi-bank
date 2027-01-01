#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
struct edge
{
    int v, a, b, c;
};
vector<edge> e[N];
int n;
long long f[N][2];
bool check(int x)
{
    for (int i = 1; i <= n; ++i)
        f[i][0] = f[i][1] = -inf;
    f[1][0] = 0;
    for (int i = 1; i < n; ++i)
    {
        for (auto t : e[i])
        {
            long long w = 1000 * t.a - 1LL * x * t.b;
            for (int j = 0; j < 2; ++j)
            {
                if (f[i][j] == -inf)
                    continue;
                int k = j | t.c;
                f[t.v][k] = max(f[t.v][k], f[i][j] + w);
            }
        }
    }
    return f[n][1] >= 0;
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, a, b, c;
        cin >> u >> v >> a >> b >> c;
        e[u].push_back({v, a, b, c});
    }
    int l = 0, r = 10000000;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
