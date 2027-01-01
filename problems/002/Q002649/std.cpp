#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N], sz[N];
long long s[N], d[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    int y = f[x];
    f[x] = find(y);
    d[x] += d[y];
    return f[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        int a = find(x);
        if (op == 1)
        {
            scanf("%d", &y);
            int b = find(y);
            if (a == b)
                continue;
            if (sz[a] < sz[b])
                swap(a, b);
            f[b] = a;
            sz[a] += sz[b];
            d[b] = s[b] - s[a];
        }
        else if (op == 2)
        {
            scanf("%d", &y);
            s[a] += y;
        }
        else
            printf("%lld\n", s[a] + d[x]);
    }
}
