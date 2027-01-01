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
int phi(int n)
{
    int ans = n;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            ans -= ans / i;
            while (n % i == 0)
                n /= i;
        }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
int main()
{
    int a, m;
    string b;
    cin >> a >> m >> b;
    int p = phi(m);
    long long e = 0;
    bool flag = 0;
    for (char c : b)
    {
        e = e * 10 + (c - '0');
        if (e >= p)
            flag = 1;
        e %= p;
    }
    if (flag)
        e += p;
    cout << power(a, e, m);
}
