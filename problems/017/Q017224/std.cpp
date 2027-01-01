#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], sz[N], f[N];
vector<int> v[N];
set<int> s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int x = n; x >= 1; --x)
    {
        sz[x] = 1;
        if (v[x].empty())
        {
            s[x].insert(a[x]);
            continue;
        }
        int y = v[x][0], z = v[x].size() == 2 ? v[x][1] : 0;
        if (sz[y] < sz[z])
            swap(y, z);
        sz[x] += sz[y] + sz[z];
        f[x] = f[y] + f[z];
        s[x].swap(s[y]);
        if (!z)
            continue;
        set<int> t;
        for (int c : s[z])
            if (s[x].count(c))
                t.insert(c);
        if (t.empty())
        {
            ++f[x];
            s[x].merge(s[z]);
        }
        else
            s[x].swap(t);
        s[z].clear();
    }
    cout << f[1] << " " << s[1].size() << " " << *s[1].begin();
}
