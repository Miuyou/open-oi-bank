#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int a[N], b[N];
long long v[N][N], f[55][N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int l = 1; l <= n; ++l)
    {
        long long sum = 0;
        for (int r = l; r <= n; ++r)
        {
            v[l][r] = v[l][r - 1] + sum * b[r];
            sum += a[r];
        }
    }
    for (int t = 0; t <= k; ++t)
        fill(f[t], f[t] + n + 1, 1LL << 60);
    f[0][0] = 0;
    for (int t = 1; t <= k; ++t)
        for (int r = t; r <= n; ++r)
            for (int j = t - 1; j < r; ++j)
                f[t][r] = min(f[t][r], f[t - 1][j] + v[j + 1][r]);
    cout << f[k][n];
}
