#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int h[N];
bool cmp(int x, int y)
{
    return h[x] > h[y];
}
void dfs(int x)
{
    for (auto y : v[x])
        dfs(y);
    sort(v[x].begin(), v[x].end(), cmp);
    int p = 0;
    for (auto y : v[x])
        h[x] = max(h[x], ++p + h[y]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    dfs(1);
    cout << h[1];
}
