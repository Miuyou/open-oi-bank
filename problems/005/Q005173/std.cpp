#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[N], sz[N];
long long c[N];
int find(int x)
{
    return x == f[x] ? x : f[x] = find(f[x]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
        cin >> c[i];
    }
    long long ans = 0;
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        x = find(x);
        y = find(y);
        if (x != y)
        {
            if (sz[x] < sz[y])
                swap(x, y);
            ans += c[x] * c[y];
            f[y] = x;
            sz[x] += sz[y];
            c[x] += c[y];
        }
        printf("%lld\n", ans);
    }
}
