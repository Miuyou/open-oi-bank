#include <bits/stdc++.h>
using namespace std;
const int N = 360;
long long a[N], b[N], c[N], f[N][N][2];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i];
    for (int d = 1; d < n; ++d)
        for (int l = 1, r = 1 + d; r <= n; ++l, ++r)
            for (int t = 0; t <= 1; ++t)
            {
                long long ans = 1LL << 60;
                for (int i = l; i <= r; ++i)
                    for (int p = 1 - t; p <= 1; ++p)
                    {
                        int u = t - (1 - p);
                        long long w = p * b[i];
                        if (l < i)
                            w = max(w, p * a[i] + f[l][i - 1][u]);
                        if (i < r)
                            w = max(w, p * c[i] + f[i + 1][r][u]);
                        ans = min(ans, w);
                    }
                f[l][r][t] = ans;
            }
    cout << f[1][n][1];
}
