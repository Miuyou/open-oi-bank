#include <bits/stdc++.h>
using namespace std;
const int N = 200005, mod = 998244353;
struct Node
{
    long long a, b, c;
} val[N], tree[4 * N];
int cnt[N];
Node mergeNode(Node x, Node y)
{
    return {x.a * y.a % mod, x.b * y.b % mod, (x.c * y.b + x.a * y.c) % mod};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tree[p] = val[l];
        return;
    }
    int mid = (l + r) / 2;
    build(2 * p, l, mid);
    build(2 * p + 1, mid + 1, r);
    tree[p] = mergeNode(tree[2 * p], tree[2 * p + 1]);
}
Node query(int p, int l, int r, int x, int y)
{
    if (x > y || y < l || r < x)
        return {1, 1, 0};
    if (x <= l && r <= y)
        return tree[p];
    int mid = (l + r) / 2;
    Node a = query(2 * p, l, mid, x, y);
    Node b = query(2 * p + 1, mid + 1, r, x, y);
    return mergeNode(a, b);
}
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    long long all = 1;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        vector<int> c(k);
        long long a = 0;
        for (int &x : c)
        {
            cin >> x;
            a += 2 * cnt[x];
            ++cnt[x];
        }
        for (int x : c)
            cnt[x] = 0;
        long long b = (1LL * k * (k - 1) - a) % mod;
        a %= mod;
        all = all * a % mod;
        val[i] = val[i + n] = {a, b, a};
    }
    long long ans = r == n ? all : 0;
    r = min(r, n - 1);
    if (l <= r)
    {
        build(1, 1, 2 * n);
        for (int i = 1; i <= n; ++i)
        {
            Node x = query(1, 1, 2 * n, i, i + l - 2);
            Node y = query(1, 1, 2 * n, i + l - 1, i + r - 1);
            Node z = query(1, 1, 2 * n, i + r, i + n - 1);
            ans = (ans + x.a * y.c % mod * z.b) % mod;
        }
    }
    cout << ans << "\n";
}
