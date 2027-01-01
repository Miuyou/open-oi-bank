#include <bits/stdc++.h>
using namespace std;
int a[5010], cnt[5010];
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        t = i;
        for (int j = 1; j <= n - i; ++j)
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
                cnt[i]++;
            }
        if (!cnt[i])
            break;
    }
    cout << t << "\n";
    for (int i = 1; i <= t; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << cnt[i];
    }
}
