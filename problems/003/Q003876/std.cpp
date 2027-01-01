#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
long long s[N], t[N], f[2][N];
int u;
long long cost(int l, int r)
{
    long long d = s[r] - s[l];
    long long z = (d + (r - l) / 2) / (r - l);
    return t[r] - t[l] - 2 * d * z + (r - l) * z * z;
}
void solve(int l, int r, int a, int b)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = a;
    long long best = 1LL << 62;
    for (int j = a; j <= b && j < m; ++j)
    {
        long long v = f[u][j] + cost(j, m);
        if (v < best)
            best = v, p = j;
    }
    f[u ^ 1][m] = best;
    solve(l, m - 1, a, p);
    solve(m + 1, r, p, b);
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        s[i] = s[i - 1] + x;
        t[i] = t[i - 1] + x * x;
        f[0][i] = cost(0, i);
    }
    for (int i = 2; i <= k; ++i)
    {
        solve(i, n, i - 1, n - 1);
        u ^= 1;
    }
    cout << f[u][n];
}
