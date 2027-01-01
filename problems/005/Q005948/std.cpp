#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
bool st[N];
void init(int n)
{
    for (int i = 2; i <= n; ++i)
        if (!st[i])
        {
            if (i <= n / i)
                for (int j = i * i; j <= n; j += i)
                    st[j] = 1;
        }
}
const int mod = 998244353;
int cnt[26];
long long fac[N];
long long inv(long long x)
{
    long long y = 1;
    for (int k = mod - 2; k; k >>= 1)
    {
        if (k & 1)
            y = y * x % mod;
        x = x * x % mod;
    }
    return y;
}
int main()
{
    string s;
    cin >> s;
    int n = s.size(), k = 0;
    init(n);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    for (char c : s)
        cnt[c - 'a']++;
    for (int i = 2; i <= n; ++i)
        if (st[i] || i <= n / 2)
            k++;
    long long ans = 0;
    for (int i = 0; i < 26; ++i)
        if (cnt[i] >= k)
        {
            long long t = fac[n - k];
            for (int j = 0; j < 26; ++j)
                t = t * inv(fac[cnt[j] - (i == j ? k : 0)]) % mod;
            ans = (ans + t) % mod;
            if (!k)
                break;
        }
    cout << ans;
}
