#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], p[N];
char s[N];
int tim[N], cnt[N], ans[N];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    int freecnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        v[i].push_back(i);
        if (s[i] == '0')
            ++freecnt;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        int owner = 0, num = 0;
        for (int y : v[i])
        {
            if (s[y] == '1')
            {
                ++num;
                owner = y;
            }
        }
        if (num == 1)
            p[owner].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '0')
            continue;
        if (p[i].empty())
        {
            ans[i] = freecnt;
            continue;
        }
        for (int x : p[i])
        {
            for (int y : v[x])
            {
                if (s[y] == '1')
                    continue;
                if (tim[y] != i)
                {
                    tim[y] = i;
                    cnt[y] = 0;
                }
                if (++cnt[y] == (int)p[i].size())
                    ++ans[i];
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);
}
