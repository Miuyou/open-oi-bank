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
int n, k, a[40], cnt[40];
long long ans, inv[40];
void dfs(int left, int low, int t, int e, long long w)
{
    if (!left)
    {
        ans = (ans + w * power(k, e)) % mod;
        return;
    }
    for (int x = low; x <= left; ++x)
    {
        if (x < left && x > left - x)
            continue;
        int add = x / 2;
        for (int j = 0; j < t; ++j)
            add += gcd(a[j], x);
        a[t] = x;
        cnt[x]++;
        dfs(left - x, x, t + 1, e + add, w * inv[x] % mod * inv[cnt[x]] % mod);
        cnt[x]--;
    }
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        inv[i] = power(i, mod - 2);
    dfs(n, 1, 0, 0, 1);
    cout << ans;
}
