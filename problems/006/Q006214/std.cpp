#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long w[N], f[N], n;
int m, t, id1[N], id2[N], p[N], cnt;
int id(long long x)
{
    return x <= m ? id1[x] : id2[n / x];
}
void init()
{
    m = sqrt(n);
    for (long long i = 1, j; i <= n; i = j + 1)
    {
        long long x = n / i;
        j = n / x;
        w[++t] = x;
        f[t] = x - 1;
        if (x <= m)
            id1[x] = t;
        else
            id2[n / x] = t;
    }
    for (int i = 2; i <= m; ++i)
    {
        if (f[id(i)] == f[id(i - 1)])
            continue;
        for (int j = 1; j <= t && w[j] >= 1LL * i * i; ++j)
            f[j] -= f[id(w[j] / i)] - cnt;
        p[++cnt] = i;
    }
}
int main()
{
    cin >> n;
    init();
    long long ans = 0;
    for (int i = 1; i <= cnt; ++i)
        ans += f[id(n / p[i])] - i;
    cout << ans;
}
