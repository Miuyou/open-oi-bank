#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], a[N], b[N], sz[N];
long long ans[N];
map<pair<int, int>, int> bag[N];
void mergeInto(int x, int y)
{
    if (sz[x] < sz[y])
    {
        swap(sz[x], sz[y]);
        bag[x].swap(bag[y]);
    }
    for (auto [key, t] : bag[y])
    {
        auto it = bag[x].find({key.second, key.first});
        if (it != bag[x].end())
            ans[x] += 1LL * t * it->second;
    }
    for (auto [key, t] : bag[y])
        bag[x][key] += t;
    sz[x] += sz[y];
    bag[y].clear();
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int i = n; i; --i)
    {
        ++bag[i][{a[i], b[i]}];
        ++sz[i];
        if (p[i])
            mergeInto(p[i], i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
}
