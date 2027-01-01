#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

int a[N], b[N], tot;
vector<int> v[N];
void dfs(int x)
{
    a[x] = ++tot;
    for (int y : v[x])
        if (!a[y])
            dfs(y);
    b[x] = ++tot;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
        if (!a[i])
            dfs(i);
    for (int i = 1; i <= n; ++i)
        printf("%d %d\n", a[i], b[i]);
}
