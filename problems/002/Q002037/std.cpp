#include <bits/stdc++.h>
using namespace std;
int pos[1000010];
int main()
{
    int n, m;
    cin >> n >> m;
    fill(pos, pos + m, -1);
    pos[0] = 0;
    int st = 0, sum = 0, ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        if (x % m == 0)
        {
            cout << -1;
            return 0;
        }
        sum = (sum + x % m + m) % m;
        if (pos[sum] >= st)
        {
            ++ans;
            st = i - 1;
        }
        pos[sum] = i;
    }
    cout << ans;
}
