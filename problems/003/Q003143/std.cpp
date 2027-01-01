#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[1000010];
int main()
{
    int n;
    cin >> n;
    f[0] = 1;
    for (int i = 3; i <= n; ++i)
    {
        long long a = (i - 1) * f[i - 1] % mod;
        long long b = (i - 1) * f[i - 3] % mod * (i - 2) % mod;
        f[i] = (a + b) % mod;
    }
    cout << f[n];
}
