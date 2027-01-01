#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
long long f[N], tr[N * 4];
int x[N], n;
void add(int u, int l, int r, int i, long long w)
{
    tr[u] = max(tr[u], w);
    if (l == r)
        return;
    int m = (l + r) / 2;
    if (i <= m)
        add(u * 2, l, m, i, w);
    else
        add(u * 2 + 1, m + 1, r, i, w);
}
long long query(int u, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return tr[u];
    int m = (l + r) / 2;
    long long ans = 0;
    if (a <= m)
        ans = query(u * 2, l, m, a, b);
    if (b > m)
        ans = max(ans, query(u * 2 + 1, m + 1, r, a, b));
    return ans;
}
int main()
{
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c, l, r, w;
        cin >> x[i] >> c >> l >> r >> w;
        for (int j : v[i])
            add(1, 1, n, x[j], f[j]);
        f[i] = query(1, 1, n, l, r) + w;
        ans = max(ans, f[i]);
        if (i + c + 1 <= n)
            v[i + c + 1].push_back(i);
    }
    cout << ans;
}
