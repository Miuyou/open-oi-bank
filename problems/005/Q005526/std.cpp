#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
int a[N], c[N], cnt;
long long sum;
bool dfs(int x)
{
    if (c[x])
        return c[x] == 2;
    c[x] = 1;
    for (int y : v[x])
        if (!dfs(y))
            return 0;
    c[x] = 2;
    sum += a[x];
    cnt++;
    return 1;
}
int main()
{
    int t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[y].push_back(x);
    }
    if (dfs(t))
        cout << cnt << " " << sum;
    else
        puts("-1");
}
