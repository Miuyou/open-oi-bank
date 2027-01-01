#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m, a[M], b[M], d[N], mark[N], ans[N];
vector<int> v[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> a[i] >> b[i];
        d[a[i]]++;
        d[b[i]]++;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x = a[i], y = b[i];
        if (d[x] > d[y] || (d[x] == d[y] && x > y))
            swap(x, y);
        v[x].push_back(y);
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int y : v[x])
            mark[y] = x;
        for (int y : v[x])
            for (int z : v[y])
                if (mark[z] == x)
                {
                    ++ans[x];
                    ++ans[y];
                    ++ans[z];
                }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);
}
