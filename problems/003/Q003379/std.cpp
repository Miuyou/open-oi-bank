#include <bits/stdc++.h>
using namespace std;
const int N = 17;
const long long inf = 1LL << 60;
long long f[1 << N][N + 1], l[N + 1], r[N + 1];
int d[N + 1][N + 1], c[N + 1];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i] >> c[i];
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= n; ++j)
            cin >> d[i][j];
    int all = (1 << n) - 1;
    for (int s = 0; s <= all; ++s)
        fill(f[s], f[s] + n + 1, inf);
    f[0][0] = 0;
    for (int s = 0; s < all; ++s)
    {
        for (int x = 0; x <= n; ++x)
        {
            if (f[s][x] == inf)
                continue;
            for (int y = 1; y <= n; ++y)
            {
                int z = 1 << (y - 1);
                if (s & z)
                    continue;
                long long t = max(l[y], f[s][x] + d[x][y]);
                if (t <= r[y])
                    f[s | z][y] = min(f[s | z][y], t + c[y]);
            }
        }
    }
    long long ans = inf;
    for (int i = 1; i <= n; ++i)
        ans = min(ans, f[all][i] + d[i][0]);
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
