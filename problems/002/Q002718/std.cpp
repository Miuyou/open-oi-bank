#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int n, l[N], r[N], tot, a[N], p[N], ans[N], t[N];
bool cmp(int x, int y)
{
    return a[x] > a[y];
}
void dfs(int x)
{
    l[x] = ++tot;
    for (auto y : v[x])
        dfs(y);
    r[x] = tot;
}
void add(int x)
{
    for (; x <= n; x += x & -x)
        t[x]++;
}
int get(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += t[x];
    return s;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        v[x].push_back(i);
    }
    dfs(1);
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1, j; i <= n; i = j)
    {
        for (j = i; j <= n && a[p[j]] == a[p[i]]; ++j)
        {
            int x = p[j];
            ans[x] = get(r[x]) - get(l[x] - 1);
        }
        for (int k = i; k < j; ++k)
            add(l[p[k]]);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
