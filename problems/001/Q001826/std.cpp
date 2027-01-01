#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], d[N], st[N];
vector<int> v[N];
int main()
{
    int n, m, top = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        ++d[x];
        ++d[y];
    }
    for (int i = 1; i <= n; ++i)
    {
        while (top && !d[st[top]])
            --top;
        int x = a[i];
        bool ok = i == 1;
        for (int y : v[x])
        {
            --d[y];
            if (y == st[top])
                ok = true;
        }
        if (!ok)
        {
            cout << i - 1;
            return 0;
        }
        st[++top] = x;
    }
    cout << n;
}
