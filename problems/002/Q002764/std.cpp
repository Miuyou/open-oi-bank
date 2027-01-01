#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
vector<int> v[N];
int to[M], w[M], d[N], p[N], a[M], cnt;
void dfs(int x)
{
    while (p[x] < (int)v[x].size())
    {
        int i = v[x][p[x]++];
        dfs(to[i]);
        a[++cnt] = i;
    }
}
int main()
{
    int n, m, s = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        scanf("%d%d%d", &x, &to[i], &w[i]);
        s = x;
        d[x]++;
        d[to[i]]--;
        v[x].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            puts("-1");
            return 0;
        }
    dfs(s);
    if (cnt < m)
    {
        puts("-1");
        return 0;
    }
    reverse(a + 1, a + m + 1);
    long long sum = 0, mn = 0;
    int pos = 0;
    for (int i = 1; i <= m; ++i)
    {
        sum += w[a[i]];
        if (sum < mn)
        {
            mn = sum;
            pos = i;
        }
    }
    if (sum < 0)
    {
        puts("-1");
        return 0;
    }
    for (int i = 0; i < m; ++i)
        printf("%d%c", a[(pos + i) % m + 1], i == m - 1 ? '\n' : ' ');
}
