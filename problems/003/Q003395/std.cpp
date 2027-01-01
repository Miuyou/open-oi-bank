#include <bits/stdc++.h>
using namespace std;
long long f[65][17][2];
int a[65];
int main()
{
    int b, n = 0;
    long long x;
    cin >> b >> x;
    do
    {
        a[++n] = x % b;
        x /= b;
    } while (x);
    f[0][0][1] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int p = 0; p < b; ++p)
        {
            for (int t = 0; t < 2; ++t)
            {
                int hi = t ? a[n - i] : b - 1;
                for (int d = p; d <= hi; ++d)
                    f[i + 1][d][t && d == hi] += f[i][p][t];
            }
        }
    }
    long long ans = 0;
    for (int p = 0; p < b; ++p)
        ans += f[n][p][0] + f[n][p][1];
    cout << ans;
}
