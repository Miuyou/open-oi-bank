#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], cost[N];
int main()
{
    int n, k, b, ans = 0;
    cin >> n >> k >> b;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int j = 29; j >= 0; --j)
    {
        int cnt[31] = {};
        for (int i = 1; i <= n; ++i)
            ++cnt[cost[i] + 1 - ((a[i] >> j) & 1)];
        int left = k, sum = 0;
        for (int i = 0; i <= 30 && left; ++i)
        {
            int take = min(left, cnt[i]);
            left -= take;
            sum += take * i;
        }
        if (sum <= b)
        {
            ans |= 1 << j;
            for (int i = 1; i <= n; ++i)
                cost[i] += 1 - ((a[i] >> j) & 1);
        }
    }
    cout << ans;
}
