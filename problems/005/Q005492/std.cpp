#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

int a[N], cnt[N], tot;
long long ans;
map<vector<int>, int> id;
int dfs(int x, int p)
{
    vector<int> b;
    for (int y : v[x])
        if (y != p)
            b.push_back(dfs(y, x));
    sort(b.begin(), b.end());
    b.push_back(a[x]);
    int &k = id[b];
    if (!k)
        k = ++tot;
    ans += cnt[k]++;
    return k;
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << ans;
}
