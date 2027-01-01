#include <bits/stdc++.h>
using namespace std;
const int H = 100;
const long long inf = 1LL << 60;
long long f[1010][H + 1];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int j = 0; j <= m; ++j)
        fill(f[j], f[j] + H + 1, -inf);
    f[0][0] = 0;
    long long ans = 0;
    while (n--)
    {
        int t, h, a, b;
        cin >> t >> h >> a >> b;
        for (int j = m - t; j >= 0; --j)
            for (int u = 0; u <= H; ++u)
            {
                if (f[j][u] == -inf)
                    continue;
                int x = max(u, h);
                long long v = f[j][u] + a + (u > h ? b : 0);
                f[j + t][x] = max(f[j + t][x], v);
                ans = max(ans, v);
            }
    }
    cout << ans;
}
