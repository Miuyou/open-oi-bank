#include <bits/stdc++.h>
using namespace std;
int h;
long long calc(long long x, long long y)
{
    if (x < 0 || y < 0)
        return 0;
    long long f[2][2] = {{0, 0}, {0, 1}};
    for (int i = h - 1; i >= 0; --i)
    {
        int a = x >> i & 1, b = y >> i & 1;
        long long g[2][2] = {};
        for (int s = 0; s < 2; ++s)
        {
            for (int t = 0; t < 2; ++t)
            {
                if (!f[s][t])
                    continue;
                for (int u = 0; u <= (s ? a : 1); ++u)
                {
                    for (int v = 0; v <= (t ? b : 1); ++v)
                    {
                        if (u && v)
                            continue;
                        g[s && u == a][t && v == b] += f[s][t];
                    }
                }
            }
        }
        memcpy(f, g, sizeof(f));
    }
    return f[0][0] + f[0][1] + f[1][0] + f[1][1];
}
int main()
{
    int q;
    cin >> h >> q;
    while (q--)
    {
        long long x1, y1, x2, y2;
        scanf("%lld%lld%lld%lld", &x1, &y1, &x2, &y2);
        long long ans = calc(x2, y2) - calc(x1 - 1, y2) - calc(x2, y1 - 1) + calc(x1 - 1, y1 - 1);
        printf("%lld\n", ans);
    }
}
