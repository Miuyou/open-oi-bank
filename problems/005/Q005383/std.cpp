#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, r, d[N];
long long a[N];
vector<int> v[N];
void dfs(int x, int fa)
{
    for (int y : v[x])
        if (y != fa)
        {
            d[y] = d[x] + 1;
            dfs(y, x);
            a[x] += a[y];
        }
}
int main()
{
    cin >> n >> r;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(r, 0);
    for (int i = 1; i <= n; ++i)
        cout << d[i] << " " << a[i] << "\n";
}
