#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], q[N], cnt[N];
int main()
{
    int n, k, l = 1, r = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        cnt[a[i]]++;
        if (i > k)
            cnt[a[i - k]]--;
        while (l <= r && q[l] <= i - k)
            l++;
        while (l <= r && a[q[r]] < a[i])
            r--;
        q[++r] = i;
        if (i >= k)
            printf("%d %d\n", q[l], cnt[a[q[l]]]);
    }
}
