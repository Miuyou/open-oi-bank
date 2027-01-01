#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int v, c;
} t[N * 4];
vector<int> pos[N];
node merge(node a, node b)
{
    if (a.v == b.v)
        return {a.v, a.c + b.c};
    if (a.c > b.c)
        return {a.v, a.c - b.c};
    return {b.v, b.c - a.c};
}
void build(int x, int l, int r)
{
    if (l == r)
    {
        int v;
        cin >> v;
        t[x] = {v, 1};
        pos[v].push_back(l);
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    t[x] = merge(t[x * 2], t[x * 2 + 1]);
}
int L, R;
node query(int x, int l, int r)
{
    if (L <= l && r <= R)
        return t[x];
    int mid = (l + r) / 2;
    if (R <= mid)
        return query(x * 2, l, mid);
    if (L > mid)
        return query(x * 2 + 1, mid + 1, r);
    return merge(query(x * 2, l, mid), query(x * 2 + 1, mid + 1, r));
}
int main()
{
    int n, q, z = 0;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        cin >> L >> R;
        L = (L + z) % n + 1;
        R = (R + z) % n + 1;
        if (L > R)
            swap(L, R);
        auto &a = pos[query(1, 1, n).v];
        int c = upper_bound(a.begin(), a.end(), R) - lower_bound(a.begin(), a.end(), L),
            len = R - L + 1;
        z = max(len % 2, 2 * c - len);
        printf("%d\n", z);
    }
}
