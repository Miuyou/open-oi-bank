#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; i * j <= n; ++j)
            g[i * j] += a[i] * a[j];
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; i * j <= n; ++j)
            f[i * j] += g[i] * a[j];
    }
    for (int i = 1; i * i <= n; ++i)
    {
        for (int j = 1; i * i * j <= n; ++j)
            f[i * i * j] -= 3 * a[i] * a[i] * a[j];
    }
    for (int i = 1; i * i * i <= n; ++i)
        f[i * i * i] += 2 * a[i] * a[i] * a[i];
    for (int i = 1; i <= n; ++i)
        cout << f[i] / 6 << (i == n ? '\n' : ' ');
}
