#include <bits/stdc++.h>
using namespace std;
const int N = 310;
long long h[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int len = 2; len < n; ++len)
    {
        for (int l = 1; l + len <= n; ++l)
        {
            int r = l + len;
            f[l][r] = 1LL << 60;
            for (int k = l + 1; k < r; ++k)
            {
                long long d = max({h[l], h[k], h[r]}) - min({h[l], h[k], h[r]});
                f[l][r] = min(f[l][r], f[l][k] + f[k][r] + d * d);
            }
        }
    }
    cout << f[1][n];
}
