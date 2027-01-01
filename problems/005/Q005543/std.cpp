#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

int d[N], w[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        d[x]++;
        d[y]++;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i] & 1)
            ans += w[i];
    cout << ans;
}
