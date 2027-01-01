#include <bits/stdc++.h>
using namespace std;
const int V = 100;
const long long inf = 1LL << 60;
long long f[2][V + 1][V + 1];
int main()
{
    int n;
    cin >> n;
    for (int x = 0; x <= V; ++x)
        fill(f[0][x], f[0][x] + V + 1, inf);
    f[0][0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, c, d, l, r, t = i % 2;
        cin >> a >> b >> c >> d >> l >> r;
        for (int x = 0; x <= V; ++x)
            fill(f[t][x], f[t][x] + V + 1, inf);
        for (int x = 0; x <= V; ++x)
            for (int y = 0; y <= V; ++y)
            {
                long long v = f[1 - t][x][y];
                if (v == inf)
                    continue;
                int z = max(y, r), u = min(V, x + a), w = max(0, z - b);
                if (u >= l)
                    f[t][u][z] = min(f[t][u][z], v + c);
                if (x < l)
                    continue;
                f[t][x][z] = min(f[t][x][z], v);
                f[t][x][w] = min(f[t][x][w], v + d);
            }
    }
    long long ans = inf;
    for (int x = 0; x <= V; ++x)
        ans = min(ans, f[n % 2][x][0]);
    cout << (ans == inf ? -1 : ans);
}
