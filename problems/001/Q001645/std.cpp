#include <bits/stdc++.h>
using namespace std;
pair<int, int> a[200010];
int n, w;
bool check(int p)
{
    int l = 1, r = n;
    while (l < r)
    {
        if (l == p)
            ++l;
        if (r == p)
            --r;
        if (l >= r)
            break;
        if (a[l].first + a[r].first > w)
            return false;
        ++l;
        --r;
    }
    return true;
}
int main()
{
    cin >> n >> w;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].first);
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    int l = 1, r = n + 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    string ans(n, '0');
    for (int i = l; i <= n; ++i)
        ans[a[i].second - 1] = '1';
    cout << ans;
}
