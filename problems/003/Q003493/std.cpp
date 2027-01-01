#include <bits/stdc++.h>
using namespace std;
long long s[255];
long double f[255][255];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long sum = s[r] - s[l - 1];
            f[l][r] = sum - 1;
            for (int k = l; k <= r; ++k)
            {
                long double p = (s[k] - s[k - 1]) * 1.0L / sum;
                f[l][r] += p * (f[l][k - 1] + f[k + 1][r]);
            }
        }
    }
    printf("%.12Lf\n", f[1][n]);
}
