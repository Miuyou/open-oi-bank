#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int pre[N], pos[N], st[N], ed[N];
void solve(int l, int r, int p)
{
    if (l > r)
        return;
    int x = pre[p], h = pos[x];
    st[x] = p;
    if (h > l)
    {
        int y = pre[p + 1];
        ed[x] = p + 1 + pos[y] - l;
        solve(l, h - 1, p + 1);
    }
    solve(h + 1, r, p + 1 + h - l);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> pre[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x] = i;
    }
    solve(1, n, 1);
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        if (!ed[x])
            cout << -1;
        else if (k == ed[x])
            cout << x;
        else if (k >= st[x] && k < ed[x])
            cout << pre[k + 1];
        else
            cout << pre[k];
        cout << "\n";
    }
}
