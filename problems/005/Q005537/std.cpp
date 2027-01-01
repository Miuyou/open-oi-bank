#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

vector<int> v[N];
int c[N], p[N], cnt[N];
bool dfs(int x, int k)
{
    c[x] = k;
    for (int y : v[x])
    {
        if (c[y] == k)
            return 0;
        if (!c[y] && !dfs(y, 3 - k))
            return 0;
    }
    return 1;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < 2; ++j)
        {
            int x;
            cin >> x;
            if (++cnt[x] > 2 || p[x] == i)
            {
                puts("0");
                return 0;
            }
            if (p[x])
            {
                v[i].push_back(p[x]);
                v[p[x]].push_back(i);
            }
            p[x] = i;
        }
    int ans = 1;
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            if (!dfs(i, 1))
            {
                puts("0");
                return 0;
            }
            ans = ans * 2 % 998244353;
        }
    cout << ans;
}
