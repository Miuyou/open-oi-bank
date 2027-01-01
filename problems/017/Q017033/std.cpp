#include <bits/stdc++.h>
using namespace std;
const int N = 1010, inf = 2000000000;
int a[N], f[55][N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int t = 0; t <= k; ++t)
        fill(f[t], f[t] + n + 1, -inf);
    f[0][0] = inf;
    for (int t = 1; t <= k; ++t)
    {
        for (int i = t; i <= n; ++i)
        {
            int sum = 0, l = a[i], r = a[i];
            for (int j = i - 1; j >= t - 1; --j)
            {
                sum += a[j + 1];
                l = min(l, a[j + 1]);
                r = max(r, a[j + 1]);
                f[t][i] = max(f[t][i], min(f[t - 1][j], sum - r + l));
            }
        }
    }
    cout << f[k][n];
}
