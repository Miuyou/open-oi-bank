#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
const int mod = 998244353;
int a[N], l[N], r[N], s[N];
long long den = 1;
int dfs(int x)
{
    if (!x)
        return 0;
    int len = dfs(l[x]) + dfs(r[x]) + 1;
    den = den * len % mod;
    return len;
}
long long power(long long x, int b)
{
    long long ans = 1;
    while (b)
    {
        if (b & 1)
            ans = ans * x % mod;
        x = x * x % mod;
        b >>= 1;
    }
    return ans;
}
int main()
{
    int n, top = 0;
    cin >> n;
    long long fac = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        a[x] = i;
        fac = fac * i % mod;
    }
    for (int i = 1; i <= n; ++i)
    {
        while (top && a[s[top]] > a[i])
            l[i] = s[top--];
        if (top)
            r[s[top]] = i;
        s[++top] = i;
    }
    dfs(s[1]);
    cout << fac * power(den, mod - 2) % mod;
}
