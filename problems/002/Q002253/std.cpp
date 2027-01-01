#include <bits/stdc++.h>
using namespace std;
long long f[2010];
int main()
{
    long long s;
    int k, m;
    cin >> s >> k >> m;
    for (int i = 1; i <= k; ++i)
    {
        long long x;
        cin >> x;
        s -= x;
    }
    if (s < 0)
    {
        cout << "0\n";
        return 0;
    }
    for (int i = 1; i < k; ++i)
        f[i] = s + i;
    for (int i = 2; i < k; ++i)
    {
        long long d = i;
        for (int j = 1; j < k && d > 1; ++j)
        {
            long long g = gcd(f[j], d);
            f[j] /= g;
            d /= g;
        }
    }
    long long ans = 1 % m;
    for (int i = 1; i < k; ++i)
        ans = ans * (f[i] % m) % m;
    cout << ans << "\n";
}
