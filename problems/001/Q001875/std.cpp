#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n;
long long a[N], b[N], budget;
bool check(int k)
{
    int l = 1, r = 1, t = 0;
    long long cost = 0;
    int cnt = (n - 2) % (k - 1) + 2;
    while (n - l + 1 + t - r + 1 > 1)
    {
        long long sum = 0;
        for (int i = 0; i < cnt; ++i)
        {
            if (l <= n && (r > t || a[l] <= b[r]))
                sum += a[l++];
            else
                sum += b[r++];
        }
        b[++t] = sum;
        cost += sum;
        if (cost > budget)
            return false;
        cnt = k;
    }
    return true;
}
int main()
{
    cin >> n >> budget;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    sort(a + 1, a + n + 1);
    if (!check(n))
    {
        cout << -1;
        return 0;
    }
    int l = 2, r = n;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
