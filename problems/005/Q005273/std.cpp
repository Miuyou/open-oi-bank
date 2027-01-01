#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int x, y, d, id;
} a[N], b[N];
int q;
long long s[N], ans[N];
void add(int x, int d)
{
    for (; x <= q; x += x & -x)
        s[x] += d;
}
void cdq(int l, int r)
{
    if (l == r)
        return;
    int m = (l + r) / 2;
    cdq(l, m);
    cdq(m + 1, r);
    int i = l, k = l;
    for (int j = m + 1; j <= r; ++j)
    {
        while (i <= m && a[i].x <= a[j].x)
        {
            if (!a[i].id)
                add(a[i].y, a[i].d);
            b[k++] = a[i++];
        }
        if (a[j].id)
            for (int x = a[j].y; x; x -= x & -x)
                ans[a[j].id] += s[x];
        b[k++] = a[j];
    }
    for (int j = l; j < i; ++j)
        if (!a[j].id)
            add(a[j].y, -a[j].d);
    while (i <= m)
        b[k++] = a[i++];
    for (int j = l; j <= r; ++j)
        a[j] = b[j];
}
int main()
{
    cin >> q;
    int m = 0;
    for (int i = 1; i <= q; ++i)
    {
        int t;
        cin >> t >> a[i].x >> a[i].y;
        if (t == 1)
            cin >> a[i].d;
        else
            a[i].id = ++m;
    }
    cdq(1, q);
    for (int i = 1; i <= m; ++i)
        cout << ans[i] << '\n';
}
