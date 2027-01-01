#include <bits/stdc++.h>
using namespace std;
const int N = 360;
long long s[N], f[N][N];
int c[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i < n; ++i)
        cin >> c[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = 1e18;
            for (int k = l; k < r; ++k)
            {
                long long t = f[l][k] + f[k + 1][r] + c[k] * (s[r] - s[l - 1]);
                f[l][r] = min(f[l][r], t);
            }
        }
    }
    cout << f[1][n];
}
