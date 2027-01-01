#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int mx[N][18], mn[N][18], lg[N];
long long sum[N];
long long cost(int i, int m, long long b)
{
    int j = lg[m], l = i - m + (1 << j);
    int x = max(mx[l][j], mx[i][j]);
    int y = min(mn[l][j], mn[i][j]);
    return sum[i] - sum[i - m] + b * (x - y);
}
int main()
{
    int n, s = 0;
    cin >> n;
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        long long b, k;
        cin >> x >> b >> k;
        x += s;
        sum[i] = sum[i - 1] + x;
        mx[i][0] = mn[i][0] = x;
        for (int j = 1; (1 << j) <= i; ++j)
        {
            int p = i - (1 << (j - 1));
            mx[i][j] = max(mx[i][j - 1], mx[p][j - 1]);
            mn[i][j] = min(mn[i][j - 1], mn[p][j - 1]);
        }
        int l = 0, r = i;
        while (l < r)
        {
            int m = (l + r + 1) / 2;
            if (cost(i, m, b) <= k)
                l = m;
            else
                r = m - 1;
        }
        s = l;
        cout << s << (i == n ? '\n' : ' ');
    }
}
