#include <bits/stdc++.h>
using namespace std;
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
    int n, q, p, z = 0;
    scanf("%d%d%d", &n, &q, &p);
    map<int, int> cnt;
    long long v = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        ++cnt[a];
        if (a % p == 0)
            ++z;
        else
            v = v * a % p;
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        auto it = cnt.find(x);
        if (x != y && it != cnt.end())
        {
            int c = it->second;
            cnt.erase(it);
            cnt[y] += c;
            if (x % p == 0)
                z -= c;
            else
                v = v * power(power(x, c, p), p - 2, p) % p;
            if (y % p == 0)
                z += c;
            else
                v = v * power(y, c, p) % p;
        }
        printf("%lld\n", z ? 0 : v);
    }
}
