#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
const long long inf = 1LL << 60;
long long f[2][N][4];
int main()
{
    int n, b, u, v;
    cin >> n >> b >> u >> v;
    for (int j = 0; j <= b; ++j)
        fill(f[0][j], f[0][j] + 4, -inf);
    f[0][0][u] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int t = i % 2, k;
        cin >> k;
        for (int j = 0; j <= b; ++j)
            fill(f[t][j], f[t][j] + 4, -inf);
        while (k--)
        {
            int x, y, c, w;
            cin >> x >> y >> c >> w;
            for (int j = 0; j + c <= b; ++j)
                if (f[1 - t][j][x] != -inf)
                    f[t][j + c][y] = max(f[t][j + c][y], f[1 - t][j][x] + w);
        }
    }
    long long ans = -inf;
    for (int j = 0; j <= b; ++j)
        ans = max(ans, f[n % 2][j][v]);
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
