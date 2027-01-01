#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N], d[N], cnt;
void dfs(int x)
{
    if (!x)
        return;
    cnt++;
    dfs(a[x]);
    dfs(b[x]);
}
int main()
{
    int n, root = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        d[a[i]]++;
        d[b[i]]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] > 1)
        {
            puts("-1");
            return 0;
        }
        if (!d[i])
        {
            if (root)
            {
                puts("-1");
                return 0;
            }
            root = i;
        }
    }
    if (!root || b[root])
    {
        puts("-1");
        return 0;
    }
    dfs(root);
    cout << (cnt == n ? root : -1);
}
