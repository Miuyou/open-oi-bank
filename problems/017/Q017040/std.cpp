#include <bits/stdc++.h>
using namespace std;
const int N = 100010, inf = 1000000000;
int a[2 * N], d[N], f[2][110];
int main()
{
    int n, h;
    cin >> n >> h;
    for (int i = 1; i <= 2 * n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i];
        int t = i % 2;
        fill(f[t], f[t] + h + 1, inf);
        for (int x = 0; x <= h; ++x)
        {
            int y = d[i] - x;
            if (y < 0 || y > h)
                continue;
            int c = abs(x - a[i]) + abs(y - a[2 * n + 1 - i]);
            if (i == 1)
            {
                f[t][x] = c;
                continue;
            }
            for (int u = max(0, x - 1); u <= min(h, x + 1); ++u)
            {
                if (abs(d[i - 1] - u - y) > 1 || f[1 - t][u] == inf)
                    continue;
                f[t][x] = min(f[t][x], f[1 - t][u] + c);
            }
        }
    }
    int ans = inf;
    for (int x = 0; x <= h; ++x)
        if (abs(2 * x - d[n]) <= 1)
            ans = min(ans, f[n % 2][x]);
    cout << (ans == inf ? -1 : ans);
}
