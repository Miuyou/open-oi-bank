#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int n, m, k, c[61][61];
long long a[14], ans;
void dfs(int i, long long x, long long y, int sign)
{
    if (x & y)
        return;
    if (i == m)
    {
        int u = __builtin_popcountll(x);
        int v = __builtin_popcountll(y);
        if (u <= k && v <= n - k)
            ans += sign * c[n - u - v][k - u];
        return;
    }
    dfs(i + 1, x, y, sign);
    dfs(i + 1, x | a[i], y, -sign);
    dfs(i + 1, x, y | a[i], -sign);
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 0; i < m; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < n; ++j)
            if (s[j] == '1')
                a[i] |= 1LL << j;
    }
    for (int i = 0; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
    }
    dfs(0, 0, 0, 1);
    cout << (ans % mod + mod) % mod << "\n";
}
