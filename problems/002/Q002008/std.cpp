#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int a[200010], tree[N * 4];
void add(int u, int l, int r, int x, int v)
{
    if (l == r)
    {
        tree[u] += v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(u * 2, l, mid, x, v);
    else
        add(u * 2 + 1, mid + 1, r, x, v);
    tree[u] = gcd(tree[u * 2], tree[u * 2 + 1]);
}
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x], c = 0;
            while (x % d == 0)
            {
                x /= d;
                ++c;
            }
            add(1, 1, v, d, c);
        }
        printf("%d%c", tree[1], i == n ? '\n' : ' ');
    }
}
