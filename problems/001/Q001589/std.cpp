#include <bits/stdc++.h>
using namespace std;
int a[500010];
int main()
{
    int n, l = 1, ans, cnt = 0;
    long long k, sum = 0;
    cin >> n >> k;
    ans = n + 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        sum += a[i];
        while (sum >= k)
        {
            int len = i - l + 1;
            if (len < ans)
            {
                ans = len;
                cnt = 0;
            }
            if (len == ans)
                cnt++;
            sum -= a[l++];
        }
    }
    if (cnt)
        cout << ans << " " << cnt;
    else
        cout << "-1 0";
}
