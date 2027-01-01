#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int l[N], r[N], v[N];
multiset<int> tr[N * 4];
void change(int p, int a, int b, int id, bool add)
{
    if (l[id] <= a && b <= r[id])
    {
        if (add)
            tr[p].insert(v[id]);
        else
            tr[p].erase(tr[p].find(v[id]));
        return;
    }
    int mid = (a + b) / 2;
    if (l[id] <= mid)
        change(p * 2, a, mid, id, add);
    if (r[id] > mid)
        change(p * 2 + 1, mid + 1, b, id, add);
}
int query(int p, int a, int b, int x, int s)
{
    int best = 0;
    auto it = tr[p].lower_bound(s);
    if (it != tr[p].begin())
        best = *prev(it);
    if (a == b)
        return best;
    int mid = (a + b) / 2;
    if (x <= mid)
        return max(best, query(p * 2, a, mid, x, s));
    return max(best, query(p * 2 + 1, mid + 1, b, x, s));
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d%d%d", &l[i], &r[i], &v[i]);
            change(1, 1, n, i, true);
        }
        else if (op == 2)
        {
            int t;
            scanf("%d", &t);
            change(1, 1, n, t, false);
        }
        else
        {
            int x, s;
            scanf("%d%d", &x, &s);
            printf("%d\n", query(1, 1, n, x, s));
        }
    }
}
