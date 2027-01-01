#include <bits/stdc++.h>
using namespace std;
int p[2005];
long long s[2005];
long double f[2005];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i <= n - k; ++i)
        cin >> p[i];
    for (int i = 1; i + k - 1 <= n; ++i)
        f[i] = s[i + k - 1] - s[i - 1];
    for (int d = k + 1; d <= n; ++d)
    {
        long double q = p[n - d + 1] / 100.0L;
        for (int i = 1; i + d - 1 <= n; ++i)
            f[i] = q * f[i + 1] + (1 - q) * f[i];
    }
    printf("%.12Lf\n", f[1]);
}
