#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int d[N], cnt[N], last[N];
int main()
{
    int n, m;
    string a;
    cin >> n >> m >> a;
    a = " " + a;
    int k = 0;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        if (a[u] < a[v])
            swap(u, v);
        if (a[u] == '0')
        {
            ++k;
            ++d[u];
            ++d[v];
        }
        else if (a[v] == '0')
        {
            ++cnt[u];
            last[u] = v;
        }
    }
    int tot = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == '0' && d[i] == k)
            ++tot;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == '0')
            continue;
        if (!cnt[i])
            ans += tot;
        if (cnt[i] == 1 && d[last[i]] == k)
            ++ans;
    }
    cout << ans;
}
