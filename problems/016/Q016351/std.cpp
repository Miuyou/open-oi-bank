#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], head[N], pre[N], nxt[N];
long long a[N], b[N], ans;
void cut(int x)
{
    int y = fa[x], u = pre[x], v = nxt[x];
    long long l = u ? b[u] : a[y], r = v ? a[v] : b[y];
    ans += abs(l - r) - abs(l - a[x]) - abs(b[x] - r);
    if (u)
        nxt[u] = v;
    else
        head[y] = v;
    if (v)
        pre[v] = u;
}
void attach(int x, int y)
{
    int v = head[y];
    long long l = a[y], r = v ? a[v] : b[y];
    ans += abs(l - a[x]) + abs(b[x] - r) - abs(l - r);
    fa[x] = y;
    pre[x] = 0;
    nxt[x] = v;
    head[y] = x;
    if (v)
        pre[v] = x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        ans += abs(a[i] - b[i]);
    }
    for (int i = 2; i <= n; ++i)
        cin >> fa[i];
    for (int i = n; i >= 2; --i)
        attach(i, fa[i]);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        cut(x);
        attach(x, y);
        cout << ans << "\n";
    }
}
