#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int l[N], r[N], a[N], b[N], p[N], tot, n;
long long s[N], c[N], t[N];
void dfs(int x, int sign)
{
    l[x] = ++tot;
    b[tot] = sign;
    p[tot] = p[tot - 1] + sign;
    s[tot] = s[tot - 1] + a[x];
    for (int y : v[x])
        dfs(y, -sign);
    r[x] = tot;
}
void add(int x, long long w)
{
    long long z = w * p[x - 1];
    for (int i = x; i <= n; i += i & -i)
    {
        c[i] += w;
        t[i] += z;
    }
}
long long get(int x)
{
    long long ans = s[x];
    for (int i = x; i; i -= i & -i)
        ans += c[i] * p[x] - t[i];
    return ans;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 2; i <= n; ++i)
    {
        int y;
        scanf("%d", &y);
        v[y].push_back(i);
    }
    dfs(1, 1);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            int w;
            scanf("%d", &w);
            w *= b[l[x]];
            add(l[x], w);
            add(r[x] + 1, -w);
        }
        else
            printf("%lld\n", get(r[x]) - get(l[x] - 1));
    }
}
