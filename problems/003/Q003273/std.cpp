#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int c[3][3];
long long f[2][2010][3];
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            cin >> c[i][j];
    for (int i = 1; i <= n; ++i)
    {
        int p = i & 1, q = p ^ 1;
        for (int k = 0; k <= t; ++k)
            fill(f[p][k], f[p][k] + 3, inf);
        for (int j = 0; j < 3; ++j)
        {
            int a;
            cin >> a;
            if (a == -1)
                continue;
            if (i == 1)
            {
                f[p][0][j] = a;
                continue;
            }
            for (int k = 0; k <= t; ++k)
            {
                for (int h = 0; h < 3; ++h)
                {
                    int b = k - (j != h);
                    if (b >= 0)
                        f[p][k][j] = min(f[p][k][j], f[q][b][h] + c[h][j] + a);
                }
            }
        }
    }
    long long ans = *min_element(f[n & 1][t], f[n & 1][t] + 3);
    if (ans >= inf)
        cout << -1;
    else
        cout << ans;
}
