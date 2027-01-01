#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
set<int> s[5];
int fa[N];
long long a[N], b[N], ans;
int findroot(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = findroot(fa[x]);
}
void join(int x, int y)
{
    x = findroot(x);
    y = findroot(y);
    if (x == y)
        return;
    if (a[x] + b[x] < a[y] + b[y])
        swap(x, y);
    ans += a[x] * b[y] + b[x] * a[y];
    fa[y] = x;
    a[x] += a[y];
    b[x] += b[y];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        fa[i] = i;
        a[i] = 1 - c;
        b[i] = c;
    }
    for (int d = 1; d <= 4; ++d)
        for (int i = 1; i + d <= n; ++i)
            s[d].insert(i);
    while (q--)
    {
        int l, r, d;
        cin >> l >> r >> d;
        auto it = s[d].lower_bound(l);
        while (it != s[d].end() && *it <= r - d)
        {
            join(*it, *it + d);
            it = s[d].erase(it);
        }
        cout << ans << "\n";
    }
}
