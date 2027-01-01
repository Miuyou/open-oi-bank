#include <bits/stdc++.h>
using namespace std;
int n, a[1000010];
int peak(int l, int i, int r)
{
    return l >= 1 && r <= n && a[i] > a[l] && a[i] > a[r];
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int sum = 0, ans = -1, id = 0;
    for (int i = 2; i < n; ++i)
        sum += peak(i - 1, i, i + 1);
    for (int i = 1; i <= n; ++i)
    {
        int v = sum;
        for (int j = i - 1; j <= i + 1; ++j)
            v -= peak(j - 1, j, j + 1);
        v += peak(i - 2, i - 1, i + 1) + peak(i - 1, i + 1, i + 2);
        if (v > ans)
        {
            ans = v;
            id = i;
        }
    }
    cout << ans << " " << id;
}
