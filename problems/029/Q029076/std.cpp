#include <bits/stdc++.h>
using namespace std;
const int N = 120 + 5, D = 60;
const long long inf = 1LL << 60;
int w[N];
long long s[N], f[D][N][N];
int main()
{
    int n, L;
    cin >> n >> L;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    sort(w + 1, w + n + 1, greater<int>());
    for (int i = 1; i <= n; ++i)
        s[i] = s[i - 1] + w[i];
    for (int d = 0; d < L; ++d)
        for (int i = 0; i <= n; ++i)
            fill(f[d][i], f[d][i] + n + 1, inf);
    f[0][0][2] = 0;
    for (int d = 1; d < L; ++d)
    {
        for (int i = 0; i <= n; ++i)
        {
            for (int j = 0; i + j <= n; ++j)
            {
                if (f[d - 1][i][j] == inf)
                    continue;
                for (int k = 0; k <= j; ++k)
                {
                    int x = 2 * (j - k);
                    if (i + k + x > n)
                        continue;
                    long long cost = f[d - 1][i][j] + d * (s[i + k] - s[i]);
                    f[d][i + k][x] = min(f[d][i + k][x], cost);
                }
            }
        }
    }
    long long ans = inf;
    int lo = 0, hi = 0;
    for (int j = 0; j <= n; ++j)
    {
        int i = n - j;
        if (f[L - 1][i][j] == inf)
            continue;
        long long cost = f[L - 1][i][j] + L * (s[n] - s[i]);
        if (cost < ans)
        {
            ans = cost;
            lo = hi = j;
        }
        else if (cost == ans)
            hi = j;
    }
    if (ans == inf)
        cout << "-1\n";
    else
        cout << ans << " " << lo << " " << hi << "\n";
}
