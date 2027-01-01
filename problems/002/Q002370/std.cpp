#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long inf = 1LL << 60;
int a[205], b[205];
long long f[2][N];
int main()
{
    int n, x, y, s = 0, u = 0;
    cin >> n >> x >> y;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        s += abs(a[i]);
    }
    fill(f[0], f[0] + 2 * s + 1, -inf);
    f[0][s] = 0;
    for (int i = 1; i <= n; ++i)
    {
        copy(f[u], f[u] + 2 * s + 1, f[u ^ 1]);
        for (int j = 0; j <= 2 * s; ++j)
        {
            if (f[u][j] == -inf)
                continue;
            int t = j + a[i];
            f[u ^ 1][t] = max(f[u ^ 1][t], f[u][j] + b[i]);
        }
        u ^= 1;
    }
    long long ans = -1;
    for (int j = 0; j <= 2 * s; ++j)
    {
        if (f[u][j] != -inf)
            ans = max(ans, min(1LL * j - s - x, f[u][j] - y));
    }
    cout << ans;
}
