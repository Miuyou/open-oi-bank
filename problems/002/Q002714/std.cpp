#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int l[N], r[N], a[N * 2], s[N * 2], tot;
void dfs(int x)
{
    l[x] = ++tot;
    a[tot] = x;
    s[tot] = s[tot - 1] + 1;
    for (auto y : v[x])
    {
        dfs(y);
        a[++tot] = x;
        s[tot] = s[tot - 1];
    }
    r[x] = tot;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int x, k;
        scanf("%d%d", &x, &k);
        int t = l[x] + k;
        if (t > r[x])
            puts("-1 -1");
        else
            printf("%d %d\n", a[t], s[t] - s[l[x] - 1]);
    }
}
