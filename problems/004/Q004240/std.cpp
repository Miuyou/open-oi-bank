#include <bits/stdc++.h>
using namespace std;
long long f[405][405], a[405][405];
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> f[i][j];
    for (int i = n; i >= 1; --i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            long long v = f[i][j];
            for (int k = i + 1; k < j; ++k)
                v = (v - f[i][k] * a[k][j]) % m;
            a[i][j] = (v + m) % m;
        }
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            printf("%lld%c", a[i][j], j == n ? '\n' : ' ');
}
