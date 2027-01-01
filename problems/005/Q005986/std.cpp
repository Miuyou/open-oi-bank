#include <bits/stdc++.h>
using namespace std;
int c[500010], pos[500010];
int main()
{
    int n, m, x = 0, len = 0;
    long long ans = 0;
    cin >> n >> m;
    c[0] = 1;
    for (int i = 1, a; i <= n; ++i)
    {
        scanf("%d", &a);
        x = ((x + a) % m + m) % m;
        if (!c[x])
            pos[x] = i;
        len = max(len, i - pos[x]);
        ans += c[x];
        ++c[x];
    }
    cout << len << " " << ans;
}
