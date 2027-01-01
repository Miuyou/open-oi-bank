#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
long long c[N], a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    a[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        a[i] = (c[i] + mod) % mod * ((mod + 1) / 2) % mod;
        for (int j = 2; j <= i && j <= n / i; ++j)
        {
            long long t = a[i] * a[j] % mod;
            c[i * j] = (c[i * j] - (i == j ? t : t * 2)) % mod;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << " ";
}
