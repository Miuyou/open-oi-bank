#include <bits/stdc++.h>
using namespace std;
const int N = 22, mod = 1000000007;
int f[N][N][N], g[N][N][N];
void add(int &a, int b)
{
    a += b;
    if (a >= mod)
        a -= mod;
}
int main()
{
    int n, m;
    cin >> n >> m;
    int h = m + 1;
    f[h][h][h] = 1;
    while (n--)
    {
        int x;
        cin >> x;
        memcpy(g, f, sizeof(f));
        for (int u = 1; u <= h; ++u)
            for (int v = u; v <= h; ++v)
                for (int w = v; w <= h; ++w)
                {
                    int c = f[u][v][w];
                    if (x < u)
                        add(g[x][v][w], c);
                    else if (x < v)
                        add(g[u][x][w], c);
                    else if (x < w)
                        add(g[u][v][x], c);
                }
        memcpy(f, g, sizeof(f));
    }
    int ans = 0;
    for (int u = 1; u <= m; ++u)
        for (int v = u; v <= m; ++v)
            for (int w = v; w <= m; ++w)
                add(ans, f[u][v][w]);
    cout << ans;
}
