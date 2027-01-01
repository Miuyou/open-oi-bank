#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[N], sz[N], p[N], cnt[N];
long long s[N], ans[N];
map<long long, int> m;
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void del(long long x)
{
    if (!--m[x])
        m.erase(x);
}
void merge(int x, int y)
{
    if (!f[y])
        return;
    x = find(x);
    y = find(y);
    if (sz[x] < sz[y])
        swap(x, y);
    del(s[x]);
    del(s[y]);
    f[y] = x;
    sz[x] += sz[y];
    s[x] += s[y];
    m[s[x]]++;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &s[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = n; i; --i)
    {
        if (!m.empty())
        {
            ans[i] = m.rbegin()->first;
            cnt[i] = m.rbegin()->second;
        }
        int x = p[i];
        f[x] = x;
        sz[x] = 1;
        m[s[x]]++;
        merge(x, x - 1);
        merge(x, x + 1);
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld %d\n", ans[i], cnt[i]);
}
