#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int x[N], y[N], d[N];
int main()
{
    int n, m, cnt = 0, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i];
        d[x[i]]++;
        d[y[i]]--;
    }
    for (int i = 1; i <= n; ++i)
        if (d[i])
            cnt++;
    for (int i = 1; i <= m; ++i)
    {
        if (!cnt && x[i] == y[i])
            ans++;
        if (cnt == 2 && d[x[i]] == 2 && d[y[i]] == -2)
            ans++;
    }
    cout << ans;
}
