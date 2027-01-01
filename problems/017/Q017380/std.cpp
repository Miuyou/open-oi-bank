#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long c[200010], d[200010];
int main()
{
    int n;
    cin >> n;
    long long a = 1, b = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i] >> d[i];
        a = a * d[i] % mod;
        b = d[i] * (b + c[i]) % mod;
    }
    long long g = b;
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << g;
        long long x = (a - 1 + mod) % mod * c[i] % mod;
        g = d[i] * (g - x + mod) % mod;
    }
}
