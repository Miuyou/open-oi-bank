#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, k, a[N];
long long s[N];
bool check(int x)
{
    long long mn = 0;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = s[i - 1] + a[i] - x;
        if (i < k)
            continue;
        mn = min(mn, s[i - k]);
        if (s[i] >= mn)
            return 1;
    }
    return 0;
}
int main()
{
    cin >> n >> k;
    int l = 1000000000, r = -1000000000;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        l = min(l, a[i]);
        r = max(r, a[i]);
    }
    while (l < r)
    {
        int mid = l + (r - l + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
