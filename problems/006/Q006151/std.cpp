#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int p[N], cnt, mu[N], vis[N];
void init(int n)
{
    mu[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!vis[i])
        {
            p[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= n / i; ++j)
        {
            int x = p[j] * i;
            vis[x] = 1;
            if (i % p[j] == 0)
                break;
            mu[x] = -mu[i];
        }
    }
}
long long get(int n, int m)
{
    long long ans = 0;
    for (int i = 1, j; i <= min(n, m); i = j + 1)
    {
        j = min(n / (n / i), m / (m / i));
        ans += 1LL * (mu[j] - mu[i - 1]) * (n / i) * (m / i);
    }
    return ans;
}
int a[N], b[N], c[N], d[N];
int main()
{
    int q, n = 0;
    cin >> q;
    for (int i = 1, k; i <= q; ++i)
    {
        cin >> a[i] >> b[i] >> c[i] >> d[i] >> k;
        a[i] = (a[i] - 1) / k;
        b[i] /= k;
        c[i] = (c[i] - 1) / k;
        d[i] /= k;
        n = max(n, min(b[i], d[i]));
    }
    init(n);
    for (int i = 1; i <= n; ++i)
        mu[i] += mu[i - 1];
    for (int i = 1; i <= q; ++i)
        cout << get(b[i], d[i]) - get(a[i], d[i]) - get(b[i], c[i]) + get(a[i], c[i]) << "\n";
}
