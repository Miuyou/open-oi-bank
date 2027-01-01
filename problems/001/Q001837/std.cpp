#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int p[N], leaf[N];
void dfs(int x)
{
    if (v[x].empty())
        leaf[x] = 1;
    for (auto y : v[x])
    {
        dfs(y);
        leaf[x] += leaf[y];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        v[p[i]].push_back(i);
    }
    dfs(1);
    while (q--)
    {
        int x;
        cin >> x;
        int ans = leaf[1] - leaf[x];
        if (x != 1 && v[p[x]].size() == 1)
            ans++;
        printf("%d\n", ans);
    }
}
