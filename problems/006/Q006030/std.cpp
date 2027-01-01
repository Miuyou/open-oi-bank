#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, n, d, m;
    cin >> a >> n >> d >> m;
    long long p = d * m, z = 1 % p;
    for (; n; n >>= 1)
    {
        if (n & 1)
            z = (__int128)z * a % p;
        a = (__int128)a * a % p;
    }
    cout << z / d;
}
