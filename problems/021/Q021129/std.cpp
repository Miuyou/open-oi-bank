#include <bits/stdc++.h>
using namespace std;
const int N = 200010, inf = 1000000000;
int v[N][2], f[N][2];
int main()
{
    int n;
    cin >> n;
    for (int t = 0; t < 2; ++t)
        for (int i = 1; i <= n; ++i)
            cin >> v[i][t];
    for (int i = n; i >= 1; --i)
        for (int t = 0; t < 2; ++t)
        {
            f[i][t] = t;
            for (int j = i * 2; j <= min(n, i * 2 + 1); ++j)
            {
                int best = inf;
                for (int s = 0; s < 2; ++s)
                    if (v[j][s] >= v[i][t])
                        best = min(best, f[j][s]);
                f[i][t] = min(inf, f[i][t] + best);
            }
        }
    int ans = min(f[1][0], f[1][1]);
    cout << (ans == inf ? -1 : ans) << "\n";
}
