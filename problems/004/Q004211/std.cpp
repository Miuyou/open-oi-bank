#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
vector<int> border(const string &s)
{
    int n = s.size();
    vector<int> f(n + 1);
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[i] == s[j])
            ++j;
        f[i + 1] = j;
    }
    return f;
}
long long w[1000010];
int main()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    int d = n - border(s)[n];
    if (n % d)
        d = n;
    int t = n / d, c = count(s.begin(), s.begin() + d, '1');
    w[0] = 1;
    for (int i = 1; i <= n; ++i)
        w[i] = w[i - 1] * k % mod;
    long long ans = 0;
    for (int j = 0; j < t; ++j)
        ans += w[c * gcd(j, t)];
    cout << ans % mod * power(t, mod - 2) % mod << "\n";
}
