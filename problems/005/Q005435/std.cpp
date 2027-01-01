#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int a[N], b[N];
void dfs(int x, int fa, int d[])
{
    for (int y : v[x])
        if (y != fa)
        {
            d[y] = d[x] + 1;
            dfs(y, x, d);
        }
}
int farthest(int x, int d[])
{
    d[x] = 0;
    dfs(x, 0, d);
    return max_element(d + 1, d + n + 1) - d;
}
int main()
{
    cin >> n;
    read();
    int x = farthest(1, a), y = farthest(x, a);
    farthest(y, b);
    int ans = n, pos = 1;
    for (int i = 1; i <= n; ++i)
        if (max(a[i], b[i]) < ans)
        {
            ans = max(a[i], b[i]);
            pos = i;
        }
    cout << a[y] << " " << ans << " " << pos;
}
