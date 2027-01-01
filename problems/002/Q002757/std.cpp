#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int pos[N], b[N];
int main()
{
    int n, m, l = 1, r = 1;
    long long ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        pos[x] = i;
    }
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        b[pos[y]] = max(b[pos[y]], pos[x]);
    }
    for (int i = 1; i <= n; ++i)
    {
        b[i] = max(b[i], b[i - 1]);
        ans += i - b[i];
        if (i - b[i] > r - l + 1)
        {
            l = b[i] + 1;
            r = i;
        }
    }
    cout << ans << " " << l << " " << r;
}
