#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, fa[N], sz[N];
bool on[N];
int findroot(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = findroot(fa[x]);
}
void join(int x, int y)
{
    if (!on[y])
        return;
    x = findroot(x);
    y = findroot(y);
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}
int len(int x)
{
    if (!on[x])
        return 0;
    return sz[findroot(x)];
}
long long countat(int i)
{
    if (i < 1 || i > n)
        return 0;
    return 1LL * (len(i - 1) + 1) * (len(i + 1) + 1);
}
int main()
{
    int q;
    cin >> n >> q;
    long long ans = n;
    while (q--)
    {
        int x;
        cin >> x;
        if (!on[x])
        {
            int l = x - len(x - 1) - 1, r = x + len(x + 1) + 1;
            ans -= countat(l) + countat(x) + countat(r);
            on[x] = true;
            fa[x] = x;
            sz[x] = 1;
            join(x, x - 1);
            join(x, x + 1);
            ans += countat(l) + countat(r);
        }
        cout << ans << "\n";
    }
}
