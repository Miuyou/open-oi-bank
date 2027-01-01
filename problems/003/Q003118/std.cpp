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
vector<long long> fac, inv;
void init(int n)
{
    fac.resize(n + 1);
    inv.resize(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int k)
{
    if (k < 0 || n < k)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
int cnt[26];
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    init(n);
    long long ways = fac[n], ans = 1;
    for (char c : s)
        cnt[c - 'a']++;
    for (int x : cnt)
        ways = ways * inv[x] % mod;
    for (char c : s)
    {
        int x = c - 'a', sum = 0;
        for (int i = 0; i < x; ++i)
            sum += cnt[i];
        long long t = ways * fac[n - 1] % mod * inv[n] % mod;
        ans = (ans + t * sum) % mod;
        ways = t * cnt[x] % mod;
        cnt[x]--;
        n--;
    }
    cout << ans;
}
