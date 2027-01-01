#include <bits/stdc++.h>
using namespace std;
const int N = 510, mod = 1000000007;
long long f[2][N][N];
void add(long long &x, long long y)
{
    x = (x + y) % mod;
}
int main()
{
    int n, q;
    cin >> n >> q;
    f[0][1][1] = 1;
    for (int i = 2; i < n; ++i)
    {
        auto &a = f[i % 2];
        auto &b = f[(i + 1) % 2];
        memset(b, 0, sizeof(b));
        for (int j = 1; j < i; ++j)
            for (int p = 1; p <= min(j, i - j); ++p)
            {
                long long x = a[j][p];
                add(b[j][p], x * p);
                add(b[j + 1][p], x * p);
                add(b[j][p + 1], x * (j - p));
                add(b[j + 1][p + 1], x * (i - j - p));
            }
    }
    while (q--)
    {
        int j, p;
        scanf("%d%d", &j, &p);
        printf("%lld\n", f[n % 2][j][p]);
    }
}
