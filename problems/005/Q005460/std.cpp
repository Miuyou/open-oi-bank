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

long long s[N], ans[N];
void dfs(int x, int fa, int d)
{
    ans[1] += s[x] * d;
    for (int y : v[x])
        if (y != fa)
        {
            dfs(y, x, d + 1);
            s[x] += s[y];
        }
}
void work(int x, int fa)
{
    for (int y : v[x])
        if (y != fa)
        {
            ans[y] = ans[x] + s[1] - 2 * s[y];
            work(y, x);
        }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    read();
    dfs(1, 0, 0);
    work(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld ", ans[i]);
}
