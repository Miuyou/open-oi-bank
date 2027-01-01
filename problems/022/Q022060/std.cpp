#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], sz[N], lo[N], hi[N], best, cnt;
int ans[N], ways[N];
vector<int> edge[N];
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}
void merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (best && hi[x] - lo[x] == best)
        --cnt;
    if (best && hi[y] - lo[y] == best)
        --cnt;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    lo[x] = min(lo[x], lo[y]);
    hi[x] = max(hi[x], hi[y]);
    int d = hi[x] - lo[x];
    if (d > best)
    {
        best = d;
        cnt = 1;
    }
    else if (d == best)
        ++cnt;
}
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    for (int i = 1; i <= n; ++i)
    {
        cin >> lo[i];
        hi[i] = lo[i];
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= n; ++i)
    {
        int h;
        cin >> h;
        if (h)
            edge[h].push_back(i);
    }
    for (int k = n; k >= 1; --k)
    {
        for (int i : edge[k])
            merge(i - 1, i);
        ans[k] = best;
        ways[k] = cnt;
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " " << ways[i] << "\n";
}
