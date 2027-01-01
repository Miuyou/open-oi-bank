#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p, a, b;
        cin >> p >> a >> b;
        f[i + 1] = (2 * f[i] - f[p] + a + b + mod) % mod;
    }
    cout << f[n + 1];
}
