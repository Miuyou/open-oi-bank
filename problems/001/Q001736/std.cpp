#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
long long a[N];
int main()
{
    int n, m, cnt = 0;
    long long ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long last = 0;
        for (int j = 1; j <= m; ++j)
        {
            long long x;
            scanf("%lld", &x);
            long long s = x - a[j], v = s - last;
            if (v < 0)
            {
                cout << -1 << " " << i << " " << j;
                return 0;
            }
            if (v)
                cnt++;
            ans = max(ans, v);
            a[j] = x;
            last = s;
        }
    }
    cout << cnt << " " << ans;
}
