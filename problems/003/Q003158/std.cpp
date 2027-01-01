#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int c[4];
long long fac(int n)
{
    long long v = 1;
    for (int i = 2; i <= n; ++i)
        v = v * i % mod;
    return v;
}
int main()
{
    int n;
    string a, b;
    cin >> n >> a >> b;
    for (int i = 0; i < n; ++i)
        ++c[2 * (a[i] - '0') + b[i] - '0'];
    for (int i = 0; i < 4; ++i)
        if (!c[i])
        {
            int x = c[i ^ 1], y = c[i ^ 2], z = c[i ^ 3];
            if (x == n || y == n)
                cout << fac(n - 1) << "\n";
            else
            {
                int t = z + (x > 0) + (y > 0);
                cout << fac(t - 1) * fac(x) % mod * fac(y) % mod << "\n";
            }
            return 0;
        }
    long long ans = 2;
    for (int i = 0; i < 4; ++i)
        ans = ans * fac(c[i]) % mod;
    cout << ans << "\n";
}
