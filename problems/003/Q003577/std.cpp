#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int v[N], cnt[N];
bool dead[N];
struct heap
{
    int l[N], r[N], d[N], root[N];
    bool big;
    bool before(int x, int y)
    {
        if (v[x] != v[y])
            return big ? v[x] > v[y] : v[x] < v[y];
        return big ? x > y : x < y;
    }
    int meld(int x, int y)
    {
        if (!x || !y)
            return x + y;
        if (before(y, x))
            swap(x, y);
        r[x] = meld(r[x], y);
        if (d[l[x]] < d[r[x]])
            swap(l[x], r[x]);
        d[x] = d[r[x]] + 1;
        return x;
    }
    void join(int x, int y)
    {
        root[x] = meld(root[x], root[y]);
        root[y] = 0;
    }
    int top(int x)
    {
        int &p = root[x];
        while (dead[p])
            p = meld(l[p], r[p]);
        return p;
    }
} lo, hi;
int main()
{
    int n, q;
    cin >> n >> q;
    hi.big = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &v[i]);
        lo.root[i] = hi.root[i] = i;
        lo.d[i] = hi.d[i] = cnt[i] = 1;
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &y);
            lo.join(x, y);
            hi.join(x, y);
            cnt[x] += cnt[y];
            cnt[y] = 0;
        }
        else if (cnt[x] < 2)
            puts("0 0");
        else
        {
            int a = lo.top(x), b = hi.top(x);
            printf("%d %d\n", a, b);
            dead[a] = dead[b] = 1;
            cnt[x] -= 2;
        }
    }
}
