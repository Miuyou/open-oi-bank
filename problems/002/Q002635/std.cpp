#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[N], sz[N];
long long s[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
long long need(int x)
{
    return max(0LL, -s[x]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &s[i]);
        f[i] = i;
        sz[i] = 1;
        ans += need(i);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x = find(x);
        if (op == 1)
        {
            y = find(y);
            if (x != y)
            {
                ans -= need(x) + need(y);
                if (sz[x] < sz[y])
                    swap(x, y);
                f[y] = x;
                sz[x] += sz[y];
                s[x] += s[y];
                ans += need(x);
            }
        }
        else
        {
            ans -= need(x);
            s[x] += y;
            ans += need(x);
        }
        printf("%lld\n", ans);
    }
}
