#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], t[4 * N];
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = min(t[p * 2], t[p * 2 + 1]);
}
void update(int p, int l, int r, int x)
{
    if (l == r)
    {
        t[p] = a[x];
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        update(p * 2, l, mid, x);
    else
        update(p * 2 + 1, mid + 1, r, x);
    t[p] = min(t[p * 2], t[p * 2 + 1]);
}
int first(int p, int l, int r, int x, int y, int v)
{
    if (y < l || r < x || t[p] > v)
        return 0;
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int i = first(p * 2, l, mid, x, y, v);
    if (i)
        return i;
    return first(p * 2 + 1, mid + 1, r, x, y, v);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, 1, n);
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i;
            cin >> i >> a[i];
            update(1, 1, n, i);
        }
        else
        {
            int l, r, x, cnt = 0;
            cin >> l >> r >> x;
            while (l <= r && x >= 2)
            {
                int i = first(1, 1, n, l, r, x / 2);
                if (!i)
                    break;
                x = a[i];
                l = i + 1;
                ++cnt;
            }
            cout << cnt << " " << x << "\n";
        }
    }
}
