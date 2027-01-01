#include <bits/stdc++.h>
using namespace std;
const int N = 155;
const long long inf = 1LL << 60;
long long f[N][N][N][2], a[N], b[N], d[N], w[N];
void update(long long &x, long long y)
{
    x = min(x, y);
}
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 2; i <= n; ++i)
        cin >> d[i];
    for (int i = 1; i < n; ++i)
    {
        a[i] = a[i - 1] + w[i];
        b[i] = b[i - 1] + w[n - i + 1];
    }
    memset(f, 0x3f, sizeof f);
    f[0][0][0][0] = f[0][0][0][1] = 0;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; i + j < n; ++j)
        {
            long long s = a[i] + b[j];
            for (int k = 0; k <= i + j; ++k)
            {
                long long x = f[i][j][k][0], y = f[i][j][k][1];
                if (min(x, y) >= inf)
                    continue;
                if (i + j == n - 1)
                {
                    ans = max(ans, k);
                    continue;
                }
                long long t = min(x, y + s) + w[i + 1];
                update(f[i + 1][j][k][0], t);
                if (t <= d[i + 2])
                    update(f[i + 1][j][k + 1][0], t);
                t = min(y, x + s) + w[n - j];
                update(f[i][j + 1][k][1], t);
                if (t <= d[n - j])
                    update(f[i][j + 1][k + 1][1], t);
            }
        }
    }
    cout << ans;
}
