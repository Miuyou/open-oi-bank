#include <bits/stdc++.h>
using namespace std;
using LL = long long;
struct Basis
{
    LL b[60]{};
    bool insert(LL x)
    {
        for (int i = 59; i >= 0; --i)
        {
            if (!(x >> i & 1))
                continue;
            if (!b[i])
            {
                b[i] = x;
                return true;
            }
            x ^= b[i];
        }
        return false;
    }
    LL query(LL x) const
    {
        for (int i = 59; i >= 0; --i)
            x = max(x, x ^ b[i]);
        return x;
    }
};
const int N = 200005;
vector<LL> a[4 * N];
char op[N];
LL v[N];
int last[N];
void add(int p, int l, int r, int x, int y, LL w)
{
    if (x <= l && r <= y)
    {
        a[p].push_back(w);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(p * 2, l, mid, x, y, w);
    if (y > mid)
        add(p * 2 + 1, mid + 1, r, x, y, w);
}
void dfs(int p, int l, int r, Basis b)
{
    for (LL x : a[p])
        b.insert(x);
    if (l == r)
    {
        if (op[l] == '?')
            printf("%lld\n", b.query(v[l]));
        return;
    }
    int mid = (l + r) / 2;
    dfs(p * 2, l, mid, b);
    dfs(p * 2 + 1, mid + 1, r, b);
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        scanf(" %c%lld", &op[i], &v[i]);
        if (op[i] == '+')
            last[i] = q;
        if (op[i] == '-')
            last[v[i]] = i - 1;
    }
    for (int i = 1; i <= q; ++i)
        if (op[i] == '+')
            add(1, 1, q, i, last[i], v[i]);
    dfs(1, 1, q, Basis());
}
