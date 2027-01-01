#include <bits/stdc++.h>
using namespace std;
const int N = 9005;
long long f[2][N];
int main()
{
    int n, u = 0;
    long long c, e, t;
    cin >> n >> c >> e >> t;
    f[0][0] = e;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b;
        int w;
        cin >> a >> b >> w;
        fill(f[u ^ 1], f[u ^ 1] + 3 * i + 1, -1);
        for (int j = 0; j <= 3 * (i - 1); ++j)
        {
            long long x = f[u][j];
            if (x < 0)
                continue;
            if (x >= a)
                f[u ^ 1][j] = max(f[u ^ 1][j], x - a);
            f[u ^ 1][j + w] = max(f[u ^ 1][j + w], min(c, x + b));
        }
        u ^= 1;
    }
    for (int j = 0; j <= 3 * n; ++j)
    {
        if (f[u][j] >= t)
        {
            cout << j << " " << f[u][j];
            return 0;
        }
    }
    cout << -1;
}
