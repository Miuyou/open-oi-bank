#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int u[N], v[N], deg[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        cin >> u[i] >> v[i];
        ++deg[u[i]];
        ++deg[v[i]];
    }
    int bad = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
        bad += deg[i] > 2;
    for (int i = 1; i < n; ++i)
    {
        int a = deg[u[i]], b = deg[v[i]];
        if (bad != (a == 3) + (b == 3))
            continue;
        ans += (a == 1 ? 1 : 2) * (b == 1 ? 1 : 2);
        if (a <= 2 && b <= 2)
            --ans;
    }
    cout << ans;
}
