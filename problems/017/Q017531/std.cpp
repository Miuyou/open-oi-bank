#include <bits/stdc++.h>
using namespace std;
const int N = 2501;
bitset<N> pre[N], even[N], odd[N];
int c[N], a[N], p[N], ord[N];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        p[i] = i;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            pre[i][j] = c[i] != c[j];
    for (int k = 1; k <= d; ++k)
    {
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        sort(p + 1, p + n + 1, [](int x, int y)
             { return a[x] < a[y]; });
        if (k == 1)
            copy(p + 1, p + n + 1, ord + 1);
        bitset<N> b;
        for (int l = 1; l <= n;)
        {
            int r = l + 1;
            while (r <= n && a[p[r]] == a[p[l]])
                ++r;
            for (int i = l; i < r; ++i)
                pre[p[i]] &= b;
            for (int i = l; i < r; ++i)
                b.set(p[i]);
            l = r;
        }
    }
    int ans = 0;
    for (int k = 1; k <= n; ++k)
    {
        int v = ord[k];
        even[v].set(v);
        for (int u = 1; u <= n; ++u)
        {
            if (!pre[v][u])
                continue;
            even[v] |= odd[u];
            odd[v] |= even[u];
        }
        ans += (even[v] & odd[v]).count();
    }
    cout << ans;
}
