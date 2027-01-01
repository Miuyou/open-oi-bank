#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
struct recipe
{
    int x, y, c;
};
vector<recipe> v[N];
long long f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        g[i] = inf;
    }
    g[1] = 0;
    while (m--)
    {
        int x, y, z, c;
        cin >> x >> y >> z >> c;
        v[z].push_back({x, y, c});
    }
    for (int z = 2; z <= n; ++z)
    {
        for (auto e : v[z])
        {
            int x = e.x, y = e.y;
            f[z] = min(f[z], f[x] + f[y] + e.c);
            g[z] = min({g[z], g[x] + f[y] + e.c, f[x] + g[y] + e.c});
        }
    }
    cout << (g[n] == inf ? -1 : g[n]);
}
