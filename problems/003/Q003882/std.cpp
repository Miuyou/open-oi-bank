#include <bits/stdc++.h>
using namespace std;
const int N = 2205;
long long f[N][N], s[N], x[N];
int p[N];
long long cost(int l, int r)
{
    int m = (l + r) / 2;
    return (m - l) * x[m] - s[m - 1] + s[l - 1] + s[r] - s[m] - (r - m) * x[m];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i];
        s[i] = s[i - 1] + x[i];
        p[i] = i;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long best = 1LL << 60;
            for (int k = p[l]; k <= p[l + 1] && k < r; ++k)
            {
                long long v = f[l][k] + f[k + 1][r];
                if (v < best)
                    best = v, p[l] = k;
            }
            f[l][r] = best + cost(l, r);
        }
    }
    cout << f[1][n];
}
