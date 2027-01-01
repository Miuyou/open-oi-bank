#include <bits/stdc++.h>
using namespace std;
const int N = 1210;
int n, m, b, a[N][N], f[N][N], s[N][N];
void add(int r, int c, int k, bool rev)
{
    for (int i = 1; i <= r; ++i)
    {
        int len = 0;
        for (int j = 1; j <= c; ++j)
        {
            int x = rev ? a[j][i] : a[i][j];
            len = x >= k ? len + 1 : 0;
            f[i][j] = len >= k ? f[i - 1][j] + 1 : 0;
        }
    }
    for (int j = k; j <= c; ++j)
    {
        int u = 0;
        for (int i = r; i >= 1; --i)
        {
            u = f[i][j] ? u + 1 : 0;
            if (i + k - 1 > r)
                continue;
            int h = max(0, k - u - f[i + k - 1][j]);
            if (rev)
                s[j - k + 1][i] += h;
            else
                s[i][j - k + 1] += h;
        }
    }
}
int cost(int k)
{
    for (int i = 1; i + k - 1 <= n; ++i)
        fill(s[i] + 1, s[i] + m - k + 2, 0);
    add(n, m, k, 0);
    add(m, n, k, 1);
    int ans = 2 * k * k;
    for (int i = 1; i + k - 1 <= n; ++i)
        for (int j = 1; j + k - 1 <= m; ++j)
            ans = min(ans, s[i][j] * k);
    return ans;
}
int main()
{
    cin >> n >> m >> b;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    int l = 1, r = min(n, m), ans = 0;
    while (l <= r)
    {
        int k = (l + r) / 2, t = cost(k);
        if (t <= b)
            l = k + 1, ans = t;
        else
            r = k - 1;
    }
    cout << r << " " << ans;
}
