#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const long long inf = 1LL << 60;
int h[N], w[N][3], d[N];
long long f[2][2 * N][3];
int main()
{
    int n, b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        cin >> h[i] >> w[i][1] >> w[i][2] >> d[i];
    long long ans = inf;
    for (int s = 0; s <= 2 && s <= b; ++s)
    {
        for (int j = 0; j <= b; ++j)
            fill(f[1][j], f[1][j] + 3, inf);
        f[1][s][s] = w[1][s];
        for (int i = 2; i <= n; ++i)
        {
            int t = i % 2;
            for (int j = 0; j <= b; ++j)
                for (int x = 0; x <= 2; ++x)
                {
                    f[t][j][x] = inf;
                    if (j < x)
                        continue;
                    for (int y = 0; y <= 2; ++y)
                        if (abs(h[i] + x - h[i - 1] - y) <= d[i - 1])
                            f[t][j][x] = min(f[t][j][x], f[1 - t][j - x][y] + w[i][x]);
                }
        }
        for (int x = 0; x <= 2; ++x)
            if (abs(h[n] + x - h[1] - s) <= d[n])
                ans = min(ans, f[n % 2][b][x]);
    }
    cout << (ans == inf ? -1 : ans);
}
