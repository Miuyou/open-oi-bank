#include <bits/stdc++.h>
using namespace std;
const int N = 145;
int w[N], v[N];
long long a[N], f[N][N * 6];
int main()
{
    int n;
    long long c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> v[i];
    long long base = *min_element(a + 1, a + n + 1);
    int d = 0;
    for (int i = 1; i <= n; ++i)
    {
        w[i] = a[i] - base;
        d += w[i];
    }
    for (int i = 0; i <= n; ++i)
        fill(f[i], f[i] + d + 1, -1);
    f[0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int k = i; k; --k)
        {
            for (int j = w[i]; j <= d; ++j)
            {
                if (f[k - 1][j - w[i]] >= 0)
                    f[k][j] = max(f[k][j], f[k - 1][j - w[i]] + v[i]);
            }
        }
    }
    long long ans = 0, m = 0;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= d; ++j)
        {
            long long x = base * i + j;
            if (x > c)
                continue;
            if (f[i][j] > ans || (f[i][j] == ans && x < m))
            {
                ans = f[i][j];
                m = x;
            }
        }
    }
    cout << ans << " " << m;
}
