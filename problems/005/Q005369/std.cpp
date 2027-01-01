#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
int id[N], s[N];
void dfs(int x, int t)
{
    id[x] = t;
    s[t]++;
    for (int y : v[x])
        if (!id[y])
            dfs(y, t);
}
int main()
{
    cin >> n >> m;
    while (m--)
    {
        int k;
        cin >> k;
        if (!k)
            continue;
        int x;
        cin >> x;
        for (int i = 1; i < k; ++i)
        {
            int y;
            cin >> y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
    }
    for (int i = 1; i <= n; ++i)
        if (!id[i])
            dfs(i, i);
    for (int i = 1; i <= n; ++i)
        printf("%d ", s[id[i]] - 1);
}
