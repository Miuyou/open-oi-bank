#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 1000000007;
int u[N], v[N], f[N], cnt[N];
bool seen[N];
int main()
{
    int n, p;
    cin >> n >> p;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d%d%d", &u[i], &v[i], &w);
        f[i] = (0LL + f[u[i]] + f[v[i]] + w) % p;
    }
    int a = 1, b = 1;
    seen[n] = true;
    cnt[n] = 1;
    for (int i = n; i; --i)
    {
        if (!seen[i] || !u[i])
            continue;
        int t = f[i] ? 1 : cnt[i];
        a += 2;
        b = (b + 2LL * t) % mod;
        for (int j : {u[i], v[i]})
        {
            seen[j] = true;
            cnt[j] = (cnt[j] + t) % mod;
        }
    }
    cout << f[n] << " " << a << " " << b;
}
