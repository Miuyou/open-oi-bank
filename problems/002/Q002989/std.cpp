#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
bool vis[N];
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        long long e;
        scanf("%d%lld", &p, &e);
        if (!vis[p])
        {
            vis[p] = true;
            ans = ans * (p - 1) % m;
            --e;
        }
        ans = ans * power(p, e, m) % m;
    }
    printf("%lld\n", ans);
}
