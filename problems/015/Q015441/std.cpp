#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, c[N], w[N], l[N], ord[N], tot, last[N], pre[N];
vector<int> son[N], ask[N];
long long tr[N], ans[N];
void dfs(int x)
{
    l[x] = ++tot;
    ord[tot] = x;
    for (int y : son[x])
        dfs(y);
    ask[tot].push_back(x);
}
void add(int x, long long v)
{
    for (; x <= n; x += x & -x)
        tr[x] += v;
}
long long sum(int x)
{
    long long v = 0;
    for (; x; x -= x & -x)
        v += tr[x];
    return v;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            son[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    dfs(1);
    for (int r = 1; r <= n; ++r)
    {
        int x = ord[r], t = c[x], a = pre[t], b = last[t];
        if (b)
        {
            add(a + 1, -w[ord[b]]);
            add(b + 1, w[ord[b]]);
        }
        add(b + 1, w[x]);
        add(r + 1, -w[x]);
        pre[t] = b;
        last[t] = r;
        for (int y : ask[r])
            ans[y] = sum(l[y]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
}
