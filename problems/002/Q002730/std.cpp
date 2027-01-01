#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int l[N], r[N], seen[N], a[N], tot;
void dfs(int x)
{
    l[x] = ++tot;
    for (int y : v[x])
        dfs(y);
    r[l[x]] = tot;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        v[p].push_back(i);
    }
    dfs(1);
    for (int i = 1; i <= q; ++i)
    {
        int k, t = 0;
        scanf("%d", &k);
        while (k--)
        {
            int x;
            scanf("%d", &x);
            if (seen[x] == i)
                continue;
            seen[x] = i;
            a[++t] = l[x];
        }
        sort(a + 1, a + t + 1);
        int endpos = 0, cnt = 0, sum = 0;
        for (int j = 1; j <= t; ++j)
        {
            int x = a[j];
            if (x <= endpos)
                continue;
            cnt++;
            sum += r[x] - x + 1;
            endpos = r[x];
        }
        printf("%d %d\n", cnt, sum);
    }
}
