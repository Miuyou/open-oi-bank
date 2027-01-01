#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[4010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a, g;
        cin >> a >> g;
        for (int j = 1; j < i; ++j)
            g = (g + 1LL * f[j] * f[i - j]) % mod;
        f[i] = (a + g) % mod;
    }
    cout << f[n];
}
