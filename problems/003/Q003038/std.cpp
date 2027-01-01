#include <bits/stdc++.h>
using namespace std;
int phi(int n)
{
    int ans = n;
    for (int i = 2; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        ans -= ans / i;
        while (n % i == 0)
            n /= i;
    }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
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
int main()
{
    int a, m;
    string s;
    cin >> a >> m >> s;
    int mod = 6 * phi(m);
    long long n = 0;
    for (char c : s)
        n = (n * 10 + c - '0') % mod;
    long long k = n * (n - 1) % mod * (n - 2) % mod / 6;
    cout << power(a, k, m);
}
