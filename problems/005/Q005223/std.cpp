#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int tr[N * 4], tot;
long long a[N], b[N];
long long get(int i, int x)
{
    return a[i] * x + b[i];
}
bool better(int i, int j, int x)
{
    if (!i || !j)
        return i != 0;
    long long u = get(i, x), v = get(j, x);
    return u == v ? i < j : u < v;
}
void add(int p, int l, int r, int L, int R, int i)
{
    int m = (l + r) / 2;
    if (L <= l && r <= R)
    {
        if (better(i, tr[p], m))
            swap(i, tr[p]);
        if (!i || l == r)
            return;
        if (better(i, tr[p], l))
            add(p * 2, l, m, L, R, i);
        else if (better(i, tr[p], r))
            add(p * 2 + 1, m + 1, r, L, R, i);
        return;
    }
    if (L <= m)
        add(p * 2, l, m, L, R, i);
    if (R > m)
        add(p * 2 + 1, m + 1, r, L, R, i);
}
int query(int p, int l, int r, int x)
{
    if (l == r)
        return tr[p];
    int m = (l + r) / 2;
    int i = x <= m ? query(p * 2, l, m, x) : query(p * 2 + 1, m + 1, r, x);
    return better(i, tr[p], x) ? i : tr[p];
}
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int t, l, r;
        cin >> t >> l;
        if (t == 1)
        {
            ++tot;
            cin >> r >> a[tot] >> b[tot];
            b[tot] -= a[tot] * l;
            add(1, 1, n, l, r, tot);
        }
        else
        {
            int i = query(1, 1, n, l);
            if (i)
                cout << get(i, l) << ' ' << i << '\n';
            else
                puts("-1 0");
        }
    }
}
