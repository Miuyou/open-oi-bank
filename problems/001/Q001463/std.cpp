#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[1000010];
int main()
{
    int n, q;
    cin >> n >> q;
    f[0] = 1;
    long long s = 0;
    for (int i = 2; i <= n; i += 2)
    {
        f[i] = (3 * f[i - 2] + 2 * s) % mod;
        s = (s + f[i - 2]) % mod;
    }
    cout << f[n] << "\n";
    while (q--)
    {
        int k;
        scanf("%d", &k);
        long long c = k % 2 ? 0 : (k == 2 ? 3 : 2);
        printf("%lld\n", c * f[n - k] % mod);
    }
}
