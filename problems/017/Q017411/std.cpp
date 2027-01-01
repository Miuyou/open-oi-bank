#include <bits/stdc++.h>
using namespace std;
const int N = 200010, K = 1010;
int n, k, a[N], b[N], c[N], s[K];
bool f[K * 3];
bool check(int x)
{
    for (int i = 1; i <= n; ++i)
        c[i] = c[i - 1] + (a[i] < x);
    int len = n - s[k];
    for (int j = 0; j <= s[k]; ++j)
        f[j] = c[j + len] - c[j] < (len + 1) / 2;
    for (int i = k; i >= 1; --i)
    {
        int d = s[i] - s[i - 1];
        for (int j = 0; j <= s[i - 1]; ++j)
        {
            if (i & 1)
                f[j] = f[j] || f[j + d];
            else
                f[j] = f[j] && f[j + d];
        }
    }
    return f[0];
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i], b[i] = a[i];
    for (int i = 1; i <= k; ++i)
    {
        int d;
        cin >> d;
        s[i] = s[i - 1] + d;
    }
    sort(b + 1, b + n + 1);
    int l = 1, r = unique(b + 1, b + n + 1) - b - 1;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(b[mid]))
            l = mid;
        else
            r = mid - 1;
    }
    cout << b[l];
}
