#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int main()
{
    int n, m, a[2], w, v;
    cin >> n >> m;
    cin >> a[0] >> a[1] >> w >> v;
    long long f[2][2] = {{0, -inf}, {-1LL * w * abs(a[0] - a[1]), -inf}};
    for (int i = 2; i <= n; ++i)
    {
        int b[2], c, d;
        cin >> b[0] >> b[1] >> c >> d;
        long long g[2][2] = {{-inf, -inf}, {-inf, -inf}};
        for (int j = 0; j < 2; ++j)
        {
            for (int t = 0; t < 2; ++t)
            {
                if (f[j][t] == -inf)
                    continue;
                for (int k = 0; k < 2; ++k)
                {
                    int u = b[k] > a[j];
                    long long z = f[j][t] - 1LL * c * abs(b[k] - b[0]);
                    if (t && b[k] < a[j])
                        z += v;
                    g[k][u] = max(g[k][u], z);
                }
            }
        }
        memcpy(f, g, sizeof f);
        copy(b, b + 2, a);
        v = d;
    }
    cout << max({f[0][0], f[0][1], f[1][0], f[1][1]});
}
