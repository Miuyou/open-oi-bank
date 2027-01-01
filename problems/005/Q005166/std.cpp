#include <bits/stdc++.h>
using namespace std;
const int N = 200010, inf = 1000000000;
int tag[N * 4];
long long s[N], f[N * 4];
void build(int x, int l, int r)
{
    tag[x] = inf;
    if (l == r)
    {
        cin >> f[x];
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    f[x] = f[x * 2] + f[x * 2 + 1];
}
void put(int x, int l, int r, int d)
{
    tag[x] = d;
    f[x] = s[r + d] - s[l + d - 1];
}
int L, R, D;
long long work(int x, int l, int r)
{
    if (L <= l && r <= R)
    {
        if (D != inf)
            put(x, l, r, D);
        return f[x];
    }
    int mid = (l + r) / 2;
    if (tag[x] != inf)
    {
        put(x * 2, l, mid, tag[x]);
        put(x * 2 + 1, mid + 1, r, tag[x]);
        tag[x] = inf;
    }
    long long ans = 0;
    if (L <= mid)
        ans += work(x * 2, l, mid);
    if (R > mid)
        ans += work(x * 2 + 1, mid + 1, r);
    f[x] = f[x * 2] + f[x * 2 + 1];
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, t; i <= n; ++i)
    {
        cin >> t;
        s[i] = s[i - 1] + t;
    }
    build(1, 1, n);
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int a, k;
            cin >> a >> L >> k;
            D = a - L;
            R = L + k - 1;
            work(1, 1, n);
        }
        else
        {
            cin >> L >> R;
            D = inf;
            cout << work(1, 1, n) << "\n";
        }
    }
}
