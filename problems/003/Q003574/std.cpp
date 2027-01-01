#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], d[N], root[N];
int v[N];
int cnt;
bool before(int x, int y)
{
    if (v[x] != v[y])
        return v[x] < v[y];
    return x < y;
}
int meld(int x, int y)
{
    if (!x || !y)
        return x + y;
    cnt++;
    if (before(y, x))
        swap(x, y);
    r[x] = meld(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &v[i]);
        root[i] = i;
        d[i] = 1;
    }
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        cnt = 0;
        if (op == 1)
        {
            int y;
            scanf("%d", &y);
            root[x] = meld(root[x], root[y]);
            root[y] = 0;
        }
        else
        {
            int p = root[x];
            root[x] = meld(l[p], r[p]);
        }
        int p = root[x];
        printf("%d %d %d %d\n", p, l[p], r[p], cnt);
    }
}
