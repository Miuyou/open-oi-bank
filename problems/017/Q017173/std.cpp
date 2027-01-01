#include <bits/stdc++.h>
using namespace std;
const int N = 110, inf = 1000000;
int f[N][N][N];
int main()
{
    int n;
    string s, t;
    cin >> n >> s >> t;
    s = " " + s;
    t = " " + t;
    for (int d = 1; d <= n; ++d)
        for (int i = 1; i + d - 1 <= n; ++i)
            for (int j = 1; j + d - 1 <= n; ++j)
            {
                int best = inf;
                for (int k = 0; k < d; ++k)
                {
                    if (s[i] != '?' && s[i] != t[j + k])
                        continue;
                    int h = d - k - 1;
                    int x = f[i + 1][j][k] + f[i + 1 + k][j + 1 + k][h];
                    best = min(best, x + ((k == 0) != (h == 0)));
                }
                f[i][j][d] = best;
            }
    int ans = f[1][1][n];
    cout << (ans == inf ? -1 : ans);
}
