#include <bits/stdc++.h>
using namespace std;
long long f[5010];
int main()
{
    int n, q, m;
    cin >> n >> q >> m;
    f[0] = 1 % m;
    for (int i = 2; i <= n; ++i)
    {
        for (int j = i - 1; j >= 1; --j)
            f[j] = (j * f[j] + (i - j) * f[j - 1]) % m;
        f[0] = 0;
    }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        printf("%lld\n", f[k]);
    }
}
