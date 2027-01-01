#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N], sz[N], mx[N], l[N], r[N], ans[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
int erase(int p)
{
    int x = find(p), y = find(p + 1);
    if (sz[x] < sz[y])
        swap(x, y);
    f[y] = x;
    sz[x] += sz[y];
    mx[x] = max(mx[x], mx[y]);
    return mx[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
        scanf("%d%d", &l[i], &r[i]);
    for (int i = 1; i <= n + 1; ++i)
    {
        f[i] = mx[i] = i;
        sz[i] = 1;
    }
    ans[0] = n;
    for (int i = q; i; --i)
    {
        int p = mx[find(l[i])];
        while (p <= r[i])
        {
            ans[i]++;
            ans[0]--;
            p = erase(p);
        }
    }
    for (int i = 0; i <= q; ++i)
        printf("%d ", ans[i]);
}
