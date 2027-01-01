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
    int p, n;
    cin >> p >> n;
    long long x = 1;
    for (int i = n + 1; i < p; ++i)
        x = x * i % p;
    cout << p - power(x, p - 2, p);
}
