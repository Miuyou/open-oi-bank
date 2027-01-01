#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int l[N], r[N], tot;
void dfs(int x)
{
    l[x] = ++tot;
    for (auto y : v[x])
        dfs(y);
    r[x] = tot;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        v[x].push_back(i);
    }
    dfs(1);
    bool flag = 1;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        if (l[x] > l[y])
            swap(x, y);
        if (r[x] < l[y])
            flag = 0;
    }
    puts(flag ? "YES" : "NO");
}
