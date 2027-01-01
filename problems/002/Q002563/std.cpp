#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], b[N], q[N];
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    long long sum = 0, ans = 0;
    int l = 1, r = 0, p = 1, best = 0;
    for (int i = 1; i <= n; ++i)
    {
        sum += b[i];
        while (l <= r && a[q[r]] <= a[i])
            r--;
        q[++r] = i;
        while (p <= i && sum + 1LL * (i - p + 1) * a[q[l]] > m)
        {
            if (q[l] == p)
                l++;
            sum -= b[p++];
        }
        ans += i - p + 1;
        best = max(best, i - p + 1);
    }
    cout << ans << " " << best;
}
