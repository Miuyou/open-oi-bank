#include <bits/stdc++.h>
using namespace std;
const int N = 310;
long long s[N], f[N][N];
int c[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i] >> c[i];
        s[i] += s[i - 1];
    }
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = 1e18;
            for (int k = l; k <= r; ++k)
            {
                long long x = c[k] * (s[r] - s[l - 1]);
                f[l][r] = min(f[l][r], f[l][k - 1] + f[k + 1][r] + x);
            }
        }
    }
    cout << f[1][n];
}
