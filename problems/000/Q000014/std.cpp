#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
int a[N], b[N], w[N];
long long f[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> w[i];
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            for (int k = l; k <= r; ++k)
            {
                int g = (k - l >= a[k] && r - k >= b[k]) ? w[k] : 0;
                f[l][r] = max(f[l][r], f[l][k - 1] + f[k + 1][r] + g);
            }
        }
    }
    cout << f[1][n] << '\n';
}
