#include <bits/stdc++.h>
using namespace std;
const int N = 15, inf = 1000000000;
int p[N + 1][2], l[N], r[N], f[1 << N][N + 1][2];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> p[i][0] >> p[i][1] >> l[i] >> r[i];
    memset(f, 0x3f, sizeof(f));
    f[0][n][0] = 0;
    int ans = 0;
    for (int s = 0; s < (1 << n); ++s)
    {
        for (int i = 0; i <= n; ++i)
        {
            for (int d = 0; d < 2; ++d)
                if (f[s][i][d] < inf)
                {
                    ans = max(ans, __builtin_popcount(s));
                    for (int j = 0; j < n; ++j)
                        if (!(s >> j & 1))
                        {
                            for (int b = 0; b < 2; ++b)
                            {
                                int v = max(f[s][i][d] + abs(p[i][d] - p[j][b]), l[j]) + p[j][1] - p[j][0];
                                if (v > r[j])
                                    continue;
                                int t = s | (1 << j);
                                f[t][j][1 - b] = min(f[t][j][1 - b], v);
                            }
                        }
                }
        }
    }
    cout << ans;
}
