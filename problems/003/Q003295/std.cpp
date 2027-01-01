#include <bits/stdc++.h>
using namespace std;
const int N = 55;
const long long inf = 1LL << 60;
long long f[N][N], g[N][N];
char s[N];
long long calc(long long a, long long b, char op)
{
    if (op == '+')
        return a + b;
    if (op == '-')
        return a - b;
    return a * b;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i][i];
        g[i + n][i + n] = f[i + n][i + n] = g[i][i] = f[i][i];
    }
    cin >> (s + 1);
    for (int i = 1; i <= n; ++i)
        s[i + n] = s[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= 2 * n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = inf;
            g[l][r] = -inf;
            for (int k = l; k < r; ++k)
            {
                for (long long x : {f[l][k], g[l][k]})
                {
                    for (long long y : {f[k + 1][r], g[k + 1][r]})
                    {
                        long long z = calc(x, y, s[k]);
                        f[l][r] = min(f[l][r], z);
                        g[l][r] = max(g[l][r], z);
                    }
                }
            }
        }
    }
    long long ans = -inf;
    for (int i = 1; i <= n; ++i)
        ans = max(ans, g[i][i + n - 1]);
    cout << ans << "\n";
    bool first = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (g[i][i + n - 1] != ans)
            continue;
        if (!first)
            cout << " ";
        cout << i;
        first = 0;
    }
}
