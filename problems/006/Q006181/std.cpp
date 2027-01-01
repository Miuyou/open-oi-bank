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
    long long p, k, a;
    cin >> p >> k >> a;
    long long g = gcd(k, p - 1);
    if (!a)
        cout << 1;
    else
        cout << (power(a, (p - 1) / g, p) == 1 ? g : 0);
}
