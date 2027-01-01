#include <bits/stdc++.h>
using namespace std;
long long f[65][65][2][2];
int a[65];
int main()
{
    long long n;
    int k, m = 0;
    cin >> n >> k;
    do
    {
        a[++m] = n % 2;
        n /= 2;
    } while (n);
    f[0][0][0][1] = 1;
    for (int i = 0; i < m; ++i)
    {
        int x = a[m - i];
        for (int j = 0; j <= k; ++j)
        {
            for (int p = 0; p < 2; ++p)
            {
                for (int t = 0; t < 2; ++t)
                {
                    int hi = t ? x : 1;
                    for (int d = 0; d <= hi && j + d <= k; ++d)
                    {
                        if (p && d)
                            continue;
                        f[i + 1][j + d][d][t && d == x] += f[i][j][p][t];
                    }
                }
            }
        }
    }
    long long ans = 0;
    for (int p = 0; p < 2; ++p)
        ans += f[m][k][p][0] + f[m][k][p][1];
    cout << ans;
}
