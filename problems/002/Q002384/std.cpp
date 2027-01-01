#include <bits/stdc++.h>
using namespace std;
const int N = 410;
long long a[N], f[N][N];
int main()
{
    int n;
    cin >> n >> a[0] >> a[n + 1];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long d = abs(a[l - 1] - a[r + 1]);
            for (int k = l; k <= r; ++k)
                f[l][r] = max(f[l][r], f[l][k - 1] + f[k + 1][r] + a[k] * d);
        }
    }
    cout << f[1][n];
}
