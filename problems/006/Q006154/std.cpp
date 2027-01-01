#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int pr[N], tot, mu[N];
bool vis[N];
void init(int n)
{
    mu[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!vis[i])
        {
            pr[++tot] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= tot && pr[j] <= n / i; ++j)
        {
            int x = i * pr[j];
            vis[x] = 1;
            if (i % pr[j] == 0)
                break;
            mu[x] = -mu[i];
        }
    }
}
long long get(long long x)
{
    long long ans = 0;
    for (long long i = 1; i * i <= x; ++i)
        ans += mu[i] * (x / (i * i));
    return ans;
}
int main()
{
    long long l, r, k;
    cin >> l >> r >> k;
    init(sqrt(r) + 1);
    k += get(l - 1);
    if (get(r) < k)
    {
        cout << -1;
        return 0;
    }
    while (l < r)
    {
        long long m = (l + r) / 2;
        if (get(m) >= k)
            r = m;
        else
            l = m + 1;
    }
    cout << l;
}
