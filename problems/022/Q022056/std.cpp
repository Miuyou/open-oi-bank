#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int n, q[N];
long long low, high, a[N], t[N], s[N];
bool check(int x)
{
    for (int i = 1; i < 2 * n; ++i)
        s[i] = a[i] - x * t[i];
    int p = 0, l = 0, r = 0;
    for (int j = 1; j < 2 * n; ++j)
    {
        while (p < n && t[p] <= t[j] - low)
        {
            while (l < r && s[q[r - 1]] >= s[p])
                --r;
            q[r++] = p++;
        }
        while (l < r && (q[l] < j - n || t[q[l]] < t[j] - high))
            ++l;
        if (l < r && s[q[l]] <= s[j])
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> low >> high;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> t[i];
        a[i + n] = a[i];
        t[i + n] = t[i];
    }
    for (int i = 1; i < 2 * n; ++i)
    {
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
