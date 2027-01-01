#include <bits/stdc++.h>
using namespace std;
const int N = 2505;
int w[N][N], f[2][N], u;
char s[N];
void solve(int l, int r, int a, int b)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = a, best = 1000000000;
    for (int j = a; j <= b && j < m; ++j)
    {
        int x = f[u][j] + w[j + 1][m];
        if (x < best)
            best = x, p = j;
    }
    f[u ^ 1][m] = best;
    solve(l, m - 1, a, p);
    solve(m + 1, r, p, b);
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        cin >> (s + 1);
        for (int j = i + 1; j <= n; ++j)
            w[i][j] = w[i][j - 1] + s[j - i] - '0';
    }
    for (int i = n - 1; i; --i)
    {
        for (int j = i + 1; j <= n; ++j)
            w[i][j] += w[i + 1][j];
    }
    for (int i = 1; i <= n; ++i)
        f[0][i] = w[1][i];
    for (int i = 2; i <= k; ++i)
    {
        solve(i, n, i - 1, n - 1);
        u ^= 1;
    }
    cout << f[u][n];
}
