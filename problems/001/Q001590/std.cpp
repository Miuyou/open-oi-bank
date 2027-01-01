#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, a[N], cnt[N];
long long work(int k)
{
    fill(cnt, cnt + n + 1, 0);
    int l = 1, sum = 0;
    long long ans = 0;
    for (int r = 1; r <= n; ++r)
    {
        if (++cnt[a[r]] == 1)
            sum++;
        while (sum > k)
        {
            if (--cnt[a[l]] == 0)
                sum--;
            l++;
        }
        ans += r - l + 1;
    }
    return ans;
}
int main()
{
    int k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    cout << work(k) - work(k - 1);
}
