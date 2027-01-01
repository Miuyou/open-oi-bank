#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
char s[N];
int c[N];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    for (int i = 1; i <= n; ++i)
        v[i].push_back(i);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '1')
        {
            for (int y : v[i])
                ++c[y];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!c[i])
        {
            cout << "NO";
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '0')
            continue;
        bool ok = true;
        for (int y : v[i])
        {
            if (c[y] == 1)
                ok = false;
        }
        if (ok)
        {
            s[i] = '0';
            for (int y : v[i])
                --c[y];
        }
    }
    cout << (s + 1);
}
