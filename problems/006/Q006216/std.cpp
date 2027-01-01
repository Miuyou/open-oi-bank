#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
long long ans, n, w[N], num[N], sum[N], pre[N];
int m, t, cnt, id1[N], id2[N];
int id(long long x)
{
    return x <= m ? id1[x] : id2[n / x];
}
void init()
{
    m = sqrt(n);
    for (long long l = 1, r; l <= n; l = r + 1)
    {
        long long x = n / l;
        r = n / x;
        w[++t] = x;
        if (x <= m)
            id1[x] = t;
        else
            id2[n / x] = t;
        num[t] = x - 1;
        sum[t] = (x % mod * ((x + 1) % mod) % mod * ((mod + 1) / 2) - 1) % mod;
    }
    for (int i = 2; i <= m; ++i)
    {
        if (num[id(i)] == num[id(i - 1)])
            continue;
        for (int j = 1; j <= t && w[j] >= 1LL * i * i; ++j)
        {
            int k = id(w[j] / i);
            if (j == 1)
                ans = (ans + i * (num[k] - cnt)) % mod;
            num[j] -= num[k] - cnt;
            sum[j] = (sum[j] - i * (sum[k] - pre[cnt])) % mod;
        }
        ++cnt;
        pre[cnt] = (pre[cnt - 1] + i) % mod;
    }
}
int main()
{
    cin >> n;
    init();
    cout << (ans + sum[1] + mod) % mod;
}
