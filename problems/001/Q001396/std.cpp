#include <bits/stdc++.h>
using namespace std;
int r[1000010], d[1000010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        r[i] = i;
        while (k--)
        {
            int j;
            cin >> j;
            r[j] = i;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        d[i]++;
        d[max(i + 1, r[i])]--;
    }
    int cnt = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cnt += d[i];
        ans = max(ans, cnt);
    }
    cout << ans;
}
