#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, a[N], b[N], c[2][N], p[N], t[N], l[N], ans[N], one[N];
vector<int> q[N];
void add(int k, int x, int v)
{
    if (!x)
        return;
    for (; x <= n; x += x & -x)
        c[k][x] += v;
}
int sum(int k, int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += c[k][x];
    return s;
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    for (int i = 1, r; i <= m; ++i)
    {
        cin >> l[i] >> r;
        q[r].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(b + 1, b + n + 1, a[i]) - b;
        add(0, p[x], -1);
        add(0, i, 1);
        add(1, t[x], -1);
        add(1, p[x], 1);
        t[x] = p[x];
        p[x] = i;
        for (int j : q[i])
        {
            ans[j] = sum(0, i) - sum(0, l[j] - 1);
            one[j] = ans[j] - sum(1, i) + sum(1, l[j] - 1);
        }
    }
    for (int i = 1; i <= m; ++i)
        printf("%d %d\n", ans[i], one[i]);
}
