#include <bits/stdc++.h>
using namespace std;
int n, a[200010];
long long countsum(long long t)
{
    int j = n;
    long long ans = 0;
    for (int i = 1; i < j; ++i)
    {
        while (i < j && 1LL * a[i] + a[j] > t)
            --j;
        ans += j - i;
    }
    return ans;
}
int main()
{
    long long l, r, sum = 0;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        sum += a[i];
    }
    sort(a + 1, a + n + 1);
    cout << countsum(sum - l) - countsum(sum - r - 1);
}
