#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], rev[N], p;
bool del[N], ans[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        rev[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (del[i])
            continue;
        p.push_back(i);
        del[i] = true;
        for (int x : rev[i])
            del[x] = true;
    }
    reverse(p.begin(), p.end());
    for (int x : p)
    {
        bool ok = true;
        for (int y : v[x])
        {
            if (ans[y])
                ok = false;
        }
        ans[x] = ok;
    }
    for (int i = 1; i <= n; ++i)
        putchar(ans[i] ? '1' : '0');
}
