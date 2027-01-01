#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 1000000007;
int nxt[N], pre[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        if ((nxt[u] && nxt[u] != v) || (pre[v] && pre[v] != u))
        {
            cout << 0;
            return 0;
        }
        nxt[u] = v;
        pre[v] = u;
    }
    int k = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (!pre[i])
        {
            k++;
            for (int j = i; j; j = nxt[j])
                cnt++;
        }
    if (!k)
    {
        int u = 1, len = 0;
        do
        {
            u = nxt[u];
            len++;
        } while (u != 1);
        cout << (len == n);
        return 0;
    }
    if (cnt < n)
    {
        cout << 0;
        return 0;
    }
    long long ans = 1;
    for (int i = 2; i < k; ++i)
        ans = ans * i % mod;
    cout << ans;
}
