#include <bits/stdc++.h>
using namespace std;
int n, a[300010];
long long work(int x)
{
    int l = 1, r = n;
    long long ans = 0;
    while (l < r)
    {
        if (a[l] + a[r] <= x)
        {
            ans += r - l;
            l++;
        }
        else
            r--;
    }
    return ans;
}
int main()
{
    int l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    cout << work(r) - work(l - 1);
}
