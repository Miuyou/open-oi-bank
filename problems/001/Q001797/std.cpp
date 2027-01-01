#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    long long l, r;
} a[N], b[N];
bool cmp(node x, node y)
{
    return x.l < y.l;
}
int read(node p[], int n)
{
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld", &p[i].l, &p[i].r);
    sort(p + 1, p + n + 1, cmp);
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!k || p[i].l > p[k].r)
            p[++k] = p[i];
        else
            p[k].r = max(p[k].r, p[i].r);
    }
    return k;
}
int main()
{
    int n, m;
    cin >> n >> m;
    n = read(a, n);
    m = read(b, m);
    int i = 1, j = 1;
    long long sum = 0, best = 0, pos = -1;
    while (i <= n && j <= m)
    {
        long long l = max(a[i].l, b[j].l), r = min(a[i].r, b[j].r);
        if (l < r)
        {
            sum += r - l;
            if (r - l > best)
            {
                best = r - l;
                pos = l;
            }
        }
        if (a[i].r < b[j].r)
            i++;
        else
            j++;
    }
    cout << sum << " " << best << " " << pos;
}
