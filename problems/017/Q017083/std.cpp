#include <bits/stdc++.h>
using namespace std;
const int N = 55, inf = 1000000000;
int f[2][N][N];
char s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (s + 1);
        int t = i % 2, best = -1;
        for (int x = 0; x <= m + 1; ++x)
            fill(f[t][x], f[t][x] + m + 2, inf);
        if (i == 1)
            f[t][1][m] = 0;
        for (int l = 1; l < m; ++l)
            for (int r = l + 1; r <= m; ++r)
            {
                if (i > 1)
                {
                    for (int x = l - 1; x <= l + 1; ++x)
                        for (int y = r - 1; y <= r + 1; ++y)
                            f[t][l][r] = min(f[t][l][r], f[1 - t][x][y] + abs(x - l) + abs(y - r));
                }
                if (f[t][l][r] < inf)
                    best = max(best, abs(s[l] - s[r]));
            }
        cout << best;
        ans = inf;
        for (int l = 1; l < m; ++l)
            for (int r = l + 1; r <= m; ++r)
            {
                if (abs(s[l] - s[r]) != best)
                    f[t][l][r] = inf;
                ans = min(ans, f[t][l][r]);
            }
    }
    cout << '\n'
         << ans;
}
