#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, l[N], r[N], d[N];
long long a[N];
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (a[x] < a[y] || (a[x] == a[y] && x > y))
        swap(x, y);
    r[x] = merge(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
int pop(int x)
{
    int t = merge(l[x], r[x]);
    l[x] = r[x] = 0;
    d[x] = 1;
    return t;
}

int p[N], rt[N], cnt[N];
long long m, sum[N];
int main()
{
    scanf("%d%lld", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%lld", &p[i], &a[i]);
        rt[i] = i;
        d[i] = cnt[i] = 1;
        sum[i] = a[i];
    }
    for (int i = n; i; --i)
    {
        while (sum[i] > m)
        {
            sum[i] -= a[rt[i]];
            --cnt[i];
            rt[i] = pop(rt[i]);
        }
        int x = p[i];
        if (x)
        {
            rt[x] = merge(rt[x], rt[i]);
            cnt[x] += cnt[i];
            sum[x] += sum[i];
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d %lld\n", cnt[i], sum[i]);
}
