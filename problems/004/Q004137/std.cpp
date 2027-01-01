#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], heavy[N];
int cnt[N];
bool on[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int b = sqrt(m) + 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j : v[i])
        {
            if ((int)v[j].size() > b)
                heavy[i].push_back(j);
        }
    }
    int both = 0, none = m;
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int c = 0, d = v[x].size();
        if (d > b)
            c = cnt[x];
        else
        {
            for (int y : v[x])
                c += on[y];
        }
        int z = on[x] ? -1 : 1;
        both += c * z;
        none -= (d - c) * z;
        on[x] = !on[x];
        for (int y : heavy[x])
            cnt[y] += z;
        printf("%d %d\n", both, none);
    }
}
