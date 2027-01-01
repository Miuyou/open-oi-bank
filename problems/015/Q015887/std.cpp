#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 200000;
int p[N], first[N], fa[N], sz[N], c[N], t[N], w[N], id[N];
map<pair<int, int>, int> cnt;
int root(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = root(fa[x]);
}
void join(int x, int y)
{
    x = root(x);
    y = root(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}
bool cmp(int x, int y)
{
    return w[x] > w[y];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= M; ++i)
    {
        if (p[i])
            continue;
        for (int j = i; j <= M; j += i)
        {
            if (!p[j])
                p[j] = i;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x >> c[i] >> t[i] >> w[i];
        ans += w[i];
        fa[i] = id[i] = i;
        sz[i] = 1;
        while (x > 1)
        {
            int d = p[x];
            if (first[d])
                join(i, first[d]);
            else
                first[d] = i;
            while (x % d == 0)
                x /= d;
        }
    }
    for (int i = 1; i <= n; ++i)
        ++cnt[{root(i), c[i]}];
    sort(id + 1, id + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        int j = id[i];
        int &v = cnt[{root(j), t[j]}];
        if (v > 0)
        {
            --v;
            ans -= w[j];
        }
    }
    cout << ans;
}
