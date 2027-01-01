#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % m;
        a = a * a % m;
    }
    return ans;
}
int main()
{
    const int p = 998244353;
    long long a, b, c;
    cin >> a >> b >> c;
    if (!b && c)
        cout << 1;
    else if (a % p == 0)
        cout << 0;
    else
        cout << power(a, power(b, c, p - 1), p);
}
