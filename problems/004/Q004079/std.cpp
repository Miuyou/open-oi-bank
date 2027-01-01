#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
long long p[N], ans[N];
int main()
{
    int n, q;
    cin >> n >> q;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = p[i - 1] * n % mod;
    long long a = 1;
    for (int d = 1; d < n; ++d)
    {
        int m = n - d;
        if (m == 1)
            ans[d] = a;
        else
            ans[d] = a * (d + 1) % mod * p[m - 2] % mod;
        a = a * (n - d - 1) % mod;
    }
    while (q--)
    {
        int d;
        scanf("%d", &d);
        printf("%lld\n", ans[d]);
    }
}
