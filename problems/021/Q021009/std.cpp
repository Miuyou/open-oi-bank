#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
struct card
{
    int x, id;
} c[N];
int ans[N];
void solve(int l, int r, int d)
{
    if (l > r)
        return;
    int u = c[l].x, v = u;
    for (int i = l + 1; i <= r; ++i)
    {
        u = min(u, c[i].x);
        v = max(v, c[i].x);
    }
    int p = (u + v) / 2, a = l, i = l, b = r;
    while (i <= b)
    {
        if (c[i].x < p)
        {
            swap(c[a], c[i]);
            ++a;
            ++i;
        }
        else if (c[i].x == p)
            ++i;
        else
        {
            swap(c[i], c[b]);
            --b;
        }
    }
    for (int j = a; j <= b; ++j)
        ans[c[j].id] = d;
    solve(l, a - 1, d + 1);
    solve(b + 1, r, d + 1);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i].x;
        c[i].id = i;
    }
    solve(1, n, 1);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
