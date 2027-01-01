#include <bits/stdc++.h>
using namespace std;
int k;
long long f[20][11];
int go(int p, int d)
{
    if (p == 10)
        return d ? d : 10;
    return abs(p - d) >= k ? d : -1;
}
long long calc(long long n)
{
    if (n < 0)
        return 0;
    int a[20], m = 0;
    do
    {
        a[++m] = n % 10;
        n /= 10;
    } while (n);
    int p = 10;
    long long ans = 0;
    for (int i = m; i; --i)
    {
        for (int d = 0; d < a[i]; ++d)
        {
            int q = go(p, d);
            if (q != -1)
                ans += f[i - 1][q];
        }
        p = go(p, a[i]);
        if (p == -1)
            return ans;
    }
    return ans + 1;
}
int main()
{
    int q;
    cin >> k >> q;
    for (int p = 0; p <= 10; ++p)
        f[0][p] = 1;
    for (int i = 1; i <= 18; ++i)
    {
        for (int p = 0; p <= 10; ++p)
        {
            for (int d = 0; d <= 9; ++d)
            {
                int t = go(p, d);
                if (t != -1)
                    f[i][p] += f[i - 1][t];
            }
        }
    }
    while (q--)
    {
        long long l, r;
        cin >> l >> r;
        cout << calc(r) - calc(l - 1) << '\n';
    }
}
