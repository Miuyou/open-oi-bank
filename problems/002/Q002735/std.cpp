#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N], l[N], r[N], b[N * 2], tot;
long long sum[N * 8], mx[N * 8];
void dfs(int x)
{
    l[x] = ++tot;
    b[tot] = x;
    for (auto y : v[x])
        dfs(y);
    r[x] = ++tot;
    b[tot] = -x;
}
void up(int p)
{
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
    mx[p] = max(mx[p * 2], sum[p * 2] + mx[p * 2 + 1]);
}
void build(int p, int L, int R)
{
    if (L == R)
    {
        int x = b[L];
        sum[p] = x > 0 ? a[x] : -a[-x];
        mx[p] = x > 0 ? a[x] : -(1LL << 60);
        return;
    }
    int mid = (L + R) / 2;
    build(p * 2, L, mid);
    build(p * 2 + 1, mid + 1, R);
    up(p);
}
void change(int p, int L, int R, int x)
{
    if (L == R)
    {
        int i = b[x];
        sum[p] = i > 0 ? a[i] : -a[-i];
        mx[p] = i > 0 ? a[i] : -(1LL << 60);
        return;
    }
    int mid = (L + R) / 2;
    if (x <= mid)
        change(p * 2, L, mid, x);
    else
        change(p * 2 + 1, mid + 1, R, x);
    up(p);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        v[p].push_back(i);
    }
    dfs(1);
    build(1, 1, tot);
    while (q--)
    {
        int x, w;
        scanf("%d%d", &x, &w);
        a[x] = w;
        change(1, 1, tot, l[x]);
        change(1, 1, tot, r[x]);
        printf("%lld\n", mx[1]);
    }
}
