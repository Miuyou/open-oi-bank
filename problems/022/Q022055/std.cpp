#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
long long low, a[N], t[N], s[N];
bool check(int x)
{
    for (int i = 1; i <= n; ++i)
        s[i] = a[i] - x * t[i];
    long long best = 1LL << 60;
    int p = 0;
    for (int j = 1; j <= n; ++j)
    {
        while (p < j && t[p] <= t[j] - low)
        {
            best = min(best, s[p]);
            ++p;
        }
        if (best <= s[j])
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> low;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> t[i];
        a[i] += a[i - 1];
        t[i] += t[i - 1];
    }
    int l = -1, r = 1000001;
    while (r - l > 1)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid;
    }
    cout << l;
}
