#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
int x[N], c[N], u, L, R;
long long f[2][N];
void solve(int l, int r, int a, int b)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = a;
    long long best = 1LL << 62;
    for (int j = max(a, m - R); j <= min(b, m - L); ++j)
    {
        long long d = x[m] - x[j + 1];
        long long v = f[u][j] + d * d + c[j + 1];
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
    cin >> n >> k >> L >> R;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> c[i];
    if (n < k * L || n > k * R)
    {
        cout << "Impossible";
        return 0;
    }
    for (int i = 1; i <= k; ++i)
    {
        solve(i * L, min(n, i * R), (i - 1) * L, min(n, (i - 1) * R));
        u ^= 1;
    }
    cout << f[u][n];
}
