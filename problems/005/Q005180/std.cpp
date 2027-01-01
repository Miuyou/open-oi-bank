#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int n, q, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int lim)
{
    for (int i = 1; i <= lim; ++i)
        fa[i] = i, sz[i] = 1;
}

map<long long, int> id;
int num(long long x)
{
    if (!id.count(x))
        id[x] = ++n;
    return id[x];
}
int a[N], b[N], t[N];
int main()
{
    cin >> q;
    init(2 * q);
    for (int i = 1; i <= q; ++i)
    {
        long long x, y;
        cin >> x >> y >> t[i];
        a[i] = num(x);
        b[i] = num(y);
        if (t[i])
            join(a[i], b[i]);
    }
    vector<int> ans;
    for (int i = 1; i <= q; ++i)
        if (!t[i] && get(a[i]) == get(b[i]))
            ans.push_back(i);
    cout << ans.size();
    for (int x : ans)
        cout << " " << x;
}
