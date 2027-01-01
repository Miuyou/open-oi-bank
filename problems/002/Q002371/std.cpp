#include <bits/stdc++.h>
using namespace std;
const int N = 505;
const int mod = 1000000007;
int f[2][N][N];
bool ok[2][N][N];
void add(int u, int x, int y, int v)
{
    ok[u][x][y] = 1;
    f[u][x][y] = (f[u][x][y] + v) % mod;
}
int main()
{
    int n, s = 0, u = 0;
    cin >> n;
    add(0, 0, 0, 1);
    for (int i = 1; i <= n; ++i)
    {
        int w, a;
        cin >> w >> a;
        for (int x = 0; x <= s + w; ++x)
        {
            fill(f[u ^ 1][x], f[u ^ 1][x] + s + w - x + 1, 0);
            fill(ok[u ^ 1][x], ok[u ^ 1][x] + s + w - x + 1, 0);
        }
        for (int x = 0; x <= s; ++x)
        {
            for (int y = 0; x + y <= s; ++y)
            {
                if (!ok[u][x][y])
                    continue;
                int v = f[u][x][y];
                if (a & 1)
                    add(u ^ 1, x + w, y, v);
                if (a & 2)
                    add(u ^ 1, x, y + w, v);
                if (a & 4)
                    add(u ^ 1, x, y, v);
            }
        }
        u ^= 1;
        s += w;
    }
    int ans = s + 1, cnt = 0;
    for (int x = 0; x <= s; ++x)
    {
        for (int y = 0; x + y <= s; ++y)
        {
            if (!ok[u][x][y])
                continue;
            int v = max({x, y, s - x - y});
            if (v < ans)
                ans = v, cnt = 0;
            if (v == ans)
                cnt = (cnt + f[u][x][y]) % mod;
        }
    }
    cout << ans << " " << cnt;
}
