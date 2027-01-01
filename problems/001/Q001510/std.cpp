#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N], x[N], ans[N];
vector<int> ask[N];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        p[a[i]] = i;
    }
    for (int i = 1; i <= q; ++i)
    {
        int t;
        scanf("%d%d", &t, &x[i]);
        ask[t].push_back(i);
    }
    for (int i = 0; i <= n; ++i)
    {
        if (i)
        {
            int j = p[i];
            swap(a[i], a[j]);
            p[a[i]] = i;
            p[a[j]] = j;
        }
        for (int id : ask[i])
            ans[id] = p[x[id]];
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
