#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[N], sz[N], cnt[N], p[N], w[N];
long long s[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &w[i]);
        f[i] = p[i] = i;
        cnt[i] = sz[i] = 1;
        s[i] = w[i];
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        int a = find(p[x]);
        if (op == 3)
        {
            printf("%d %lld\n", cnt[a], s[a]);
            continue;
        }
        scanf("%d", &y);
        int b = find(p[y]);
        if (a == b)
            continue;
        if (op == 1)
        {
            if (sz[a] < sz[b])
                swap(a, b);
            f[b] = a;
            sz[a] += sz[b];
            cnt[a] += cnt[b];
            s[a] += s[b];
        }
        else
        {
            cnt[a]--;
            cnt[b]++;
            s[a] -= w[x];
            s[b] += w[x];
            p[x] = b;
        }
    }
}
