#include <bits/stdc++.h>
using namespace std;
const int N = 310, inf = 1000000000;
int f[N][N], g[N][N];
void add(int x, int y, int v)
{
    if (x > y)
        x = y = 0;
    g[x][y] = min(g[x][y], v);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i <= m; ++i)
        fill(f[i], f[i] + m + 1, inf);
    f[1][m] = 0;
    while (n--)
    {
        int l, r, c, d;
        cin >> l >> r >> c >> d;
        memcpy(g, f, sizeof(f));
        for (int x = 1; x <= m; ++x)
            for (int y = x; y <= m; ++y)
            {
                if (f[x][y] == inf)
                    continue;
                add(max(x, l + 1), y, f[x][y] + c);
                add(x, min(y, r - 1), f[x][y] + d);
            }
        memcpy(f, g, sizeof(f));
    }
    cout << (f[0][0] == inf ? -1 : f[0][0]);
}
