#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct node
{
    long long w = LLONG_MIN / 4;
    int c = 0;
} t[2][4 * N], f[N];
vector<int> day[N];
int x[N];
node best(node a, node b)
{
    if (a.w != b.w)
        return a.w > b.w ? a : b;
    return {a.w, (a.c + b.c) % mod};
}
void add(node s[], int p, int l, int r, int pos, node z)
{
    if (l == r)
    {
        s[p] = best(s[p], z);
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid)
        add(s, p * 2, l, mid, pos, z);
    else
        add(s, p * 2 + 1, mid + 1, r, pos, z);
    s[p] = best(s[p * 2], s[p * 2 + 1]);
}
node query(node s[], int p, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return s[p];
    int mid = (l + r) / 2;
    if (b <= mid)
        return query(s, p * 2, l, mid, a, b);
    if (a > mid)
        return query(s, p * 2 + 1, mid + 1, r, a, b);
    return best(query(s, p * 2, l, mid, a, b), query(s, p * 2 + 1, mid + 1, r, a, b));
}
int main()
{
    int n;
    cin >> n;
    node ans;
    for (int i = 1; i <= n; ++i)
    {
        int v, r;
        cin >> x[i] >> v >> r;
        for (int j : day[i])
        {
            add(t[0], 1, 1, n, x[j], {f[j].w + x[j], f[j].c});
            add(t[1], 1, 1, n, x[j], {f[j].w - x[j], f[j].c});
        }
        node a = query(t[0], 1, 1, n, 1, x[i]);
        a.w -= x[i];
        node u = best(a, {0, 1});
        if (x[i] < n)
        {
            node b = query(t[1], 1, 1, n, x[i] + 1, n);
            b.w += x[i];
            u = best(u, b);
        }
        f[i] = {u.w + v, u.c};
        day[r].push_back(i);
        ans = best(ans, f[i]);
    }
    cout << ans.w << " " << ans.c;
}
