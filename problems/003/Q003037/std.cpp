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
    int d, a, m;
    string s;
    cin >> d >> a >> m >> s;
    int t = phi(m), q = 0;
    long long r = 0;
    for (char c : s)
    {
        r = r * 10 + c - '0';
        q = (10LL * q + r / d) % t;
        r %= d;
    }
    cout << power(a, q, m);
}
