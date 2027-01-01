#include <bits/stdc++.h>
using namespace std;
int f[1000010];
int main()
{
    int p, q;
    cin >> p >> q;
    f[0] = 1;
    for (int i = 1; i < p; ++i)
        f[i] = 1LL * f[i - 1] * i % p;
    while (q--)
    {
        long long n, e = 0, z = 1;
        cin >> n;
        while (n)
        {
            z = z * f[n % p] % p;
            n /= p;
            e += n;
            if (n & 1)
                z = p - z;
        }
        cout << e << ' ' << z << '\n';
    }
}
