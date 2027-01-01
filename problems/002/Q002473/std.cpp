#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], id[N], p[N], need[N], k;
vector<int> v[N];
map<int, int> c[N];
void update(int x)
{
    while (c[x][p[x]] >= k)
        p[x]++;
    need[x] = k - c[x][p[x]];
}
int main()
{
    int n, q;
    scanf("%d%d%d", &n, &q, &k);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        id[i] = i;
        p[i] = 1;
        v[i].push_back(i);
        c[i][a[i]] = 1;
        update(i);
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        x = id[x];
        y = id[y];
        if (x != y)
        {
            if (v[x].size() > v[y].size())
                swap(x, y);
            for (int i : v[x])
            {
                id[i] = y;
                v[y].push_back(i);
                c[y][a[i]]++;
            }
            update(y);
            vector<int>().swap(v[x]);
            c[x].clear();
        }
        printf("%d %d\n", p[y], need[y]);
    }
}
