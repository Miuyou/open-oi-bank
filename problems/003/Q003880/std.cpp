#include <bits/stdc++.h>
using namespace std;
const int N = 2505;
long long f[N][N], s[N], t[N];
int d[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 0; i <= n; ++i)
    {
        cin >> t[i + 1];
        t[i + 1] += t[i];
        d[i] = i;
    }
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 0; l + len <= n; ++l)
        {
            int r = l + len;
            long long best = 1LL << 60;
            for (int k = d[l]; k <= d[l + 1] && k < r; ++k)
            {
                long long v = f[l][k] + f[k + 1][r];
                if (v < best)
                    best = v, d[l] = k;
            }
            f[l][r] = best + s[r] - s[l] + t[r + 1] - t[l];
        }
    }
    cout << f[0][n];
}
