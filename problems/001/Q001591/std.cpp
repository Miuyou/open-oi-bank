#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int cnt[N], a[N];
int main()
{
    int n, l = 1;
    long long k, sum = 0, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        sum += cnt[a[i]]++;
        while (sum > k)
        {
            sum -= --cnt[a[l]];
            l++;
        }
        ans += i - l + 1;
    }
    cout << ans;
}
