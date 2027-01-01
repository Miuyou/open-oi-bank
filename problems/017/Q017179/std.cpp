#include <bits/stdc++.h>
using namespace std;
const int N = 610;
const long long inf = 1LL << 60;
long long a[N], w[N][N], f[65][N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int l = 1; l <= n; ++l)
    {
        long long s = 0, t = 0;
        for (int r = l; r <= n; ++r)
        {
            s += a[r];
            t += a[r] * a[r];
            int d = r - l + 1;
            long long v = s / d;
            w[l][r] = d * v * v - 2 * s * v + t;
            ++v;
            w[l][r] = min(w[l][r], d * v * v - 2 * s * v + t);
        }
    }
    for (int j = 0; j <= k; ++j)
        fill(f[j], f[j] + n + 1, inf);
    f[0][0] = 0;
    for (int j = 1; j <= k; ++j)
        for (int i = j; i <= n; ++i)
            for (int x = j - 1; x < i; ++x)
                f[j][i] = min(f[j][i], f[j - 1][x] + w[x + 1][i]);
    cout << f[k][n];
}
