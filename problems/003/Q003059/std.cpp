#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int a[2005];
int main()
{
    int n, p;
    cin >> n >> p;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long v = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
        {
            long long d = (a[i] - a[j] + p) % p;
            v = v * d % p * (p - d) % p;
        }
    int ans = power(v, p - 2, p);
    cout << (n % 2 ? p - ans : ans) << '\n';
}
