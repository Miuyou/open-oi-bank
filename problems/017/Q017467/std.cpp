#include <bits/stdc++.h>
using namespace std;
const int N = 2510;
int p[N][N];
long long a[N], b[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        a[i] += a[i - 1];
        b[i] += b[i - 1];
        p[i][i] = i;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long w = (a[r] - a[l - 1]) * (b[r] - b[l - 1]);
            f[l][r] = 1LL << 60;
            int end = min(r - 1, p[l + 1][r]);
            for (int k = p[l][r - 1]; k <= end; ++k)
            {
                long long x = f[l][k] + f[k + 1][r] + w;
                if (x < f[l][r])
                {
                    f[l][r] = x;
                    p[l][r] = k;
                }
            }
        }
    }
    cout << f[1][n];
}
