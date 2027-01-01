#include <bits/stdc++.h>
using namespace std;
int a[200010], n, d;
long long k;
bool check(int x)
{
    long long cnt = 0;
    for (int i = 1; i <= n; ++i)
        cnt += (a[i] + d) / (x + d);
    return cnt >= k;
}
int main()
{
    cin >> n >> k >> d;
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        r = max(r, a[i]);
    }
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
