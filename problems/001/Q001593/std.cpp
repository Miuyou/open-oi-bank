#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], cnt[N];
int main()
{
    int n, k, r = 0, sum = 0, ans = 0, num = 0;
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    for (int l = 0; l < n; ++l)
    {
        while (r < l + n)
        {
            int x = a[r % n];
            if (!cnt[x] && sum == k)
                break;
            if (!cnt[x])
                sum++;
            cnt[x]++;
            r++;
        }
        if (r - l > ans)
        {
            ans = r - l;
            num = 0;
        }
        if (r - l == ans)
            num++;
        if (--cnt[a[l]] == 0)
            sum--;
    }
    cout << ans << " " << num;
}
