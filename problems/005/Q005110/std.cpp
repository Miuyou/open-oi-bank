#include <bits/stdc++.h>
using namespace std;
int cnt[200010], id[200010];
bool bad[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        while (k--)
        {
            int x;
            cin >> x;
            ++cnt[x];
            id[x] = i;
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        if (!cnt[i])
        {
            cout << 0;
            return 0;
        }
        if (cnt[i] == 1)
            bad[id[i]] = 1;
    }
    cout << count(bad + 1, bad + n + 1, false);
    for (int i = 1; i <= n; ++i)
        if (!bad[i])
            cout << " " << i;
}
