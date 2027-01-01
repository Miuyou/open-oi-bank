#include <bits/stdc++.h>
using namespace std;
const int N = 16;
const long long inf = 1LL << 60;
int a[N][2], c[N];
long long f[1 << N][N][2];
int main()
{
    int n;
    cin >> n;
    int all = (1 << n) - 1;
    for (int s = 0; s <= all; ++s)
        for (int i = 0; i < n; ++i)
            f[s][i][0] = f[s][i][1] = inf;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i][0] >> a[i][1] >> c[i];
        f[1 << i][i][0] = 0;
        f[1 << i][i][1] = c[i];
    }
    for (int s = 1; s < all; ++s)
    {
        for (int i = 0; i < n; ++i)
        {
            for (int b = 0; b < 2; ++b)
            {
                if (f[s][i][b] == inf)
                    continue;
                for (int j = 0; j < n; ++j)
                {
                    if (s >> j & 1)
                        continue;
                    for (int t = 0; t < 2; ++t)
                    {
                        if (a[i][b ^ 1] != a[j][t])
                            continue;
                        long long &x = f[s | (1 << j)][j][t];
                        x = min(x, f[s][i][b] + t * c[j]);
                    }
                }
            }
        }
    }
    long long ans = inf;
    for (int i = 0; i < n; ++i)
        ans = min({ans, f[all][i][0], f[all][i][1]});
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
