#include <bits/stdc++.h>
using namespace std;
const int N = 300 + 10;
long long s[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        s[i] = s[i - 1] + a;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            f[l][r] = 1LL << 60;
            for (int k = l; k < r; ++k)
            {
                long long x = s[k] - s[l - 1], y = s[r] - s[k];
                f[l][r] = min(f[l][r], f[l][k] + f[k + 1][r] + abs(x - y));
            }
        }
    }
    cout << f[1][n] << '\n';
}
