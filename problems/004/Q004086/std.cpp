#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int l[N], r[N], tim, a[N];
void dfs(int x)
{
    l[x] = ++tim;
    for (int y : v[x])
        dfs(y);
    r[x] = tim;
}
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    long long sum = 0;
    for (int i = 1; i < n; ++i)
    {
        int x, y, c;
        scanf("%d%d%d", &x, &y, &c);
        v[x].push_back(y);
        a[y] = c;
        sum += c;
    }
    dfs(s);
    long long ans = sum;
    int cnt = 1;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c;
        scanf("%d%d%d", &x, &y, &c);
        if (l[y] <= l[x] && l[x] <= r[y])
            continue;
        long long z = sum - a[y] + c;
        if (z < ans)
        {
            ans = z;
            cnt = 1;
        }
        else if (z == ans)
            ++cnt;
    }
    cout << ans << " " << cnt;
}
