#include <bits/stdc++.h>
using namespace std;
long long f[20][3][2][2];
long long calc(long long x)
{
    if (x < 0)
        return 0;
    int a[20], n = 0;
    do
    {
        a[++n] = x % 10;
        x /= 10;
    } while (x);
    memset(f, 0, sizeof f);
    f[0][0][0][1] = 1;
    for (int i = 0; i < n; ++i)
    {
        int v = a[n - i];
        for (int p = 0; p < 3; ++p)
        {
            for (int h = 0; h < 2; ++h)
            {
                for (int t = 0; t < 2; ++t)
                {
                    int hi = t ? v : 9;
                    for (int d = 0; d <= hi; ++d)
                    {
                        if (p == 1 && d == 3)
                            continue;
                        int q = d == 1 ? 1 : (d == 3 ? 2 : 0);
                        int g = h || (p == 2 && d == 1);
                        f[i + 1][q][g][t && d == v] += f[i][p][h][t];
                    }
                }
            }
        }
    }
    long long ans = 0;
    for (int p = 0; p < 3; ++p)
        ans += f[n][p][1][0] + f[n][p][1][1];
    return ans;
}
int main()
{
    long long l, r;
    cin >> l >> r;
    cout << calc(r) - calc(l - 1);
}
